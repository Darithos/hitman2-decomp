// Differential test: ZWaypointCover_vf131 (0x0050F320) against the original code. Global fixtures: 0x0068E380 and 0x0068E384 (written; compared after both runs).
#include "lab.h"
#include "../../src/player/ZWaypointCover_vf131.cpp"

LAB_TEST(0x0050F320, 22, ZWaypointCover_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050F320;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068E380, 8);                                      // both dwords: starting values random, so a missing/misplaced store shows up
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t a = c.rng.u32(), b = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZWaypointCover_vf131(self, nullptr, a, b); });
    }
}
