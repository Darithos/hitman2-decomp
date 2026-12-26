// Differential test: FUN_005b05f0 (0x005B05F0, __thiscall, no argument, plain RET). The vtable is stored, then the buffer pointer p = [this+4] is freed through the global allocator 0x006A8C58
// (declared as a pointer fixture; reached through the .rdata cell 0x006643CC): an allocator object whose vtable slot 3 takes p (a NAKED mock: logs ECX, EDX, entry EAX and the argument), or, when the
// global is null, the CRT free 0x005A0D12 (call site 0x005B060C, __cdecl, a NAKED mock: logs ECX (0), entry EAX and the argument). Both mocks, like the real callees may, often return their ENTRY EAX
// (= p) unchanged, sometimes write only AL, sometimes all of EAX: the reimplementation must preload EAX like the original. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b05f0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HVFree(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    lab::rec(3, ecxv, edxIn, eaxIn, arg);
    return Leak(eaxIn);
}
// __thiscall slot 3, one stack argument, RET 4
__declspec(naked) void MVFree() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call HVFree
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl HCrt(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x005A0D12, ecxv, eaxIn, arg);
    return Leak(eaxIn);
}
// __cdecl, one stack argument, plain RET
__declspec(naked) void MCrt() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HCrt
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005B05F0, 35, FUN_005b05f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B05F0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MCrt);
    cm.sites({0x005B060C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MVFree);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        if (c.rng.below(6) == 0) lab::put32(self, 4, 0);          // a null buffer pointer
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b05f0(self, nullptr); });
    }
}
