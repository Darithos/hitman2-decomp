// Differential test: ZCAMERA_vf158 (0x004355F0) against the original code. Dword getter at this+0x18E: full EAX compared, object must be unchanged.
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf158.cpp"

LAB_TEST(0x004355F0, 7, ZCAMERA_vf158) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004355F0;
    alignas(16) uint8_t self[0x1C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x18E, c.rng.below(2) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCAMERA_vf158(self, nullptr); });
    }
}
