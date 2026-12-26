// Differential test: ZCAMERA_vf130 (0x00430560) against the original code: this[0x68] = a1, EAX = a1 (full 32 bits compared).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf130.cpp"

LAB_TEST(0x00430560, 10, ZCAMERA_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00430560;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1 = c.rng.u32();
        if ((i & 7) == 0) a1 = 0;
        if ((i & 7) == 1) a1 = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCAMERA_vf130(self, nullptr, a1); });
    }
}
