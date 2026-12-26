// Differential test: FUN_005c1a50 (0x005C1A50, container "free buffer") against the original code. __thiscall, no argument, plain RET. Paths: the byte flag [+0x14] selects [+0x00] or [+0x04] as the buffer;
// a null buffer returns 0 (EAX = 0); otherwise the global allocator pointer 0x006A8C58 (through the .rdata cell 0x006643CC) is either an object whose vtable slot 3 frees the buffer (RET 4), or null, which
// calls 0x005A0D12 (CRT free, __cdecl, one argument, mocked at its call site: non-null argument, so it always writes EAX). EAX at the ret = that call's result.
// The allocator's slot 3 is a NAKED pass-through mock (the real one, 0x0041B8B0, ends `mov al,bl`): it logs its entry EAX and returns it unchanged / with AL replaced / entirely new, so the test fails when the
// reimplementation does not load EAX = the buffer pointer before the call. [+0x00] = 0 afterwards on every path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c1a50.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl HVf3(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(3, self, arg, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MVf3() {                    // __thiscall, one stack argument (RET 4), EAX at entry is passed on
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HVf3
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl MFree(uint32_t p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x005C1A50, 63, FUN_005c1a50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C1A50;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);                                 // CRT free: __cdecl, one argument
    cm.sites({0x005C1A7F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MVf3);
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) self[0x14] = 0;
        if (c.rng.below(4) == 0) lab::put32(self, 0x00, 0);       // a null buffer when the flag selects +0
        if (c.rng.below(4) == 0) lab::put32(self, 0x04, 0);       // a null buffer when the flag selects +4
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c1a50(self, nullptr); });
    }
}
