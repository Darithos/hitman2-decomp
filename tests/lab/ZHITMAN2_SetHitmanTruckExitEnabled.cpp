// Differential test: ZHITMAN2_SetHitmanTruckExitEnabled (0x00521520, RET 4) against the original code. The truck pointer at +0x1256 (unaligned) is null a quarter of the time; the flag's low
// BYTE is 0 / 1 / random and the upper 24 bits of the stack argument are random junk (the original reads one byte). EAX = the truck pointer (or 0) is compared in full; the truck
// block (+0x499 / +0x49A) through the post-state.
#include "lab.h"
#include "../../src/player/ZHITMAN2_SetHitmanTruckExitEnabled.cpp"

LAB_TEST(0x00521520, 33, ZHITMAN2_SetHitmanTruckExitEnabled) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00521520;
    alignas(16) uint8_t self[0x1300];
    alignas(16) uint8_t truck[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(truck, sizeof truck);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, truck, sizeof truck);
        lab::putp(self, 0x1256, c.rng.below(4) == 0 ? nullptr : (void*)truck);
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(4)) { case 0: flag &= 0xFFFFFF00u; break; case 1: flag = (flag & 0xFFFFFF00u) | 1u; break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZHITMAN2_SetHitmanTruckExitEnabled(self, nullptr, flag); });
    }
}
