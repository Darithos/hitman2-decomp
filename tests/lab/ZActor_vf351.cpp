// Differential test: ZActor_vf351 (0x00469DF0) against the original code: a jump-table switch on (a1 - 1), RET 4, EAX = 0x400 or 0x40C.
//   Every a1 from -8 to 40 is driven in order (all 18 table entries, both table targets, the unsigned range check on both sides and the wrap of a1 = 0), then random values and
//   the extremes. `this` is a dummy block (the function does not read it); EAX is compared in full.
#include "lab.h"
#include "../../src/player/ZActor_vf351.cpp"

LAB_TEST(0x00469DF0, 33, ZActor_vf351) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00469DF0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kX[] = {0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x12u, 0x13u, 0x11u, 0x1u, 0xFFFFFF00u, 0x40000000u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1;
        if (i < 49 * 4) a1 = (uint32_t)((i % 49) - 8);                     // -8 .. 40, four times
        else if (i & 1) a1 = c.rng.u32();
        else a1 = kX[c.rng.below(sizeof kX / sizeof kX[0])] + (c.rng.below(3) - 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZActor_vf351(self, nullptr, a1); });
    }
}
