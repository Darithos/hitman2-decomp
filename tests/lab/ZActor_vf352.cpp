// Differential test: ZActor_vf352 (0x00465660) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf352.cpp"

LAB_TEST(0x00465660, 13, ZActor_vf352) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00465660;
    alignas(16) uint8_t self[0x550];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t arg = c.rng.u32();
        if (i % 7 == 0) arg = 0;
        if (i % 7 == 1) arg = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf352(self, nullptr, arg); });
    }
}
