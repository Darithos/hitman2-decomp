// Differential test: FUN_005ef100 (0x005EF100) against the original code: `if (!a) return 0 ; return this.vf114([this+0x4A04] + a)` (call [vt+0x1C8], one stack argument, real target
// 0x005EEA00 RET 4; EAX = a at the call). The slot is a NAKED EAX pass-through mock that logs ECX, its argument and its entry EAX (a missing preload in the reimplementation shows up
// in the log) and returns sometimes the EAX it was entered with, sometimes only AL replaced, sometimes a full random value. Full EAX compared; a == 0 is driven.
#include "lab.h"
#include "../../src/engine/FUN_005ef100.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(id, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M114() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm push 114 __asm call H1 __asm add esp, 16 __asm ret 4 }
} // namespace

LAB_TEST(0x005EF100, 30, FUN_005ef100) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EF100;
    lab::MockVT vt;
    vt.set(114, (void*)&M114);
    static alignas(16) uint8_t self[0x4A20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t a = c.rng.u32();
        if (c.rng.below(4) == 0) a = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef100(self, nullptr, a); });
    }
}
