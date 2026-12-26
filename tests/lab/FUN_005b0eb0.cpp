// Differential test: FUN_005b0eb0 (0x005B0EB0, __thiscall, RET 0x10) against the original code. The 18-entry table at 0x006997D8 (stride 0x14, 360 bytes at 0x006997D0..0x00699940 declared as
// one global block) is randomised per case; half of the cases plant the dword 0x0D at the first dword of a random entry (sometimes two entries: the FIRST must win), the others leave no
// match (entry = 0). Virtual slot 43 ([[this]+0xAC], 5 stack args, RET 0x14) is a NAKED pass-through mock that sometimes returns its entry EAX unchanged (the entry EAX is logged: the
// reimplementation must enter with EAX = a1), sometimes writes only AL, sometimes all of EAX.
#include "lab.h"
#include "../../src/engine/FUN_005b0eb0.cpp"

namespace {
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, const uint32_t* a) {
    lab::rec(slot, self, a[0], a[1], a[2], a[3], a[4], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
__declspec(naked) void M43() { __asm { lea  edx, [esp + 4]
                                       push edx
                                       push ecx
                                       push eax
                                       push 43
                                       call H1
                                       add  esp, 16
                                       ret  0x14 } }
}

LAB_TEST(0x005B0EB0, 71, FUN_005b0eb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0EB0;
    lab::MockVT vt;
    vt.set(43, (void*)&M43);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006997D0, 0x170);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        const uint32_t mode = c.rng.below(4);
        if (mode >= 1) sc.setG<uint32_t>(0x006997D8 + c.rng.below(18) * 0x14, 0xDu);
        if (mode == 3) sc.setG<uint32_t>(0x006997D8 + c.rng.below(18) * 0x14, 0xDu);
        if (mode == 2) sc.setG<uint32_t>(0x006997D8 + 17 * 0x14, 0xDu);   // last entry (the loop bound)
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::FUN_005b0eb0(self, nullptr, a1, a2, a3, a4); });
    }
}
