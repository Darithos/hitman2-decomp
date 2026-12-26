// Differential test: FUN_005b28d0 (0x005B28D0) against the original code. __thiscall, plain RET. Three paths: empty list (this->[0] == this+4: EAX = node), allocator object present
// (vtable slot 3, RET 4) and allocator null (CRT free 0x005A0D12, __cdecl, mocked at its call site). Both free mocks are NAKED and log the entry EAX (which must be `node`, so a missing
// preload shows up in the log); each returns either its entry EAX unchanged or a scripted value. node == 0 is driven too (free(NULL) returns the entry EAX in the real code).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b28d0.cpp"

namespace {
uint32_t __cdecl HFree(uint32_t p, uint32_t eaxIn) {
    lab::rec(0x005A0D12, nullptr, p, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFree() {            // __cdecl, one stack argument: HFree(arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HFree
        add  esp, 8
        ret
    }
}
uint32_t __cdecl HSlot3(void* ecxv, uint32_t p, uint32_t eaxIn) {
    lab::rec(3, ecxv, p, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MSlot3() {           // __thiscall, one stack argument (RET 4): HSlot3(ecx, arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call HSlot3
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005B28D0, 35, FUN_005b28d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B28D0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B28EC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MSlot3);
    alignas(16) uint8_t self[0x40];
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
        const uint32_t k = c.rng.below(5);
        if (k == 0) lab::putp(self, 0, self + 4);            // empty list
        else if (k == 1) lab::put32(self, 0, 0);             // node == 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b28d0(self, nullptr); });
    }
}
