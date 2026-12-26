// Differential test: ZActor_vf346 (0x00463A80) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf346.cpp"

LAB_TEST(0x00463A80, 7, ZActor_vf346) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00463A80;
    alignas(16) uint8_t self[0x500];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) lab::put32(self, 0x4CF, 0);
        if (i % 7 == 1) lab::put32(self, 0x4CF, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf346(self, nullptr); });
    }
}
