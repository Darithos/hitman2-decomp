// Differential test: ZActor_vf365 (0x00463A90) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf365.cpp"

LAB_TEST(0x00463A90, 13, ZActor_vf365) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00463A90;
    alignas(16) uint8_t self[0x5E0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t arg = c.rng.u32();
        if (i % 7 == 0) arg = 0;
        if (i % 7 == 1) arg = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf365(self, nullptr, arg); });
    }
}
