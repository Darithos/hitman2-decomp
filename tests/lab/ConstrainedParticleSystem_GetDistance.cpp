// Differential test: ConstrainedParticleSystem::GetDistance (0x004E0C80) against the original code. Signalling NaNs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_GetDistance.cpp"

LAB_TEST(0x004E0C80, 120, ConstrainedParticleSystem_GetDistance) {
    typedef float(__thiscall * Fn)(void*, int32_t, int32_t);
    const Fn original = (Fn)0x004E0C80;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::putp(self, 0x0F, parts);
        const int32_t i1 = (int32_t)c.rng.below(6), i2 = c.rng.below(4) == 0 ? i1 : (int32_t)c.rng.below(6);
        for (int p = 0; p < 6; ++p)
            for (int k = 0; k < 3; ++k) {
                const uint32_t m = c.rng.below(8);
                if (m < 5) lab::putF(parts, 0x34 * p + 0x0C + 4 * k, c.rng.f(-100.0f, 100.0f));
                else if (m == 5) lab::put32(parts, 0x34 * p + 0x0C + 4 * k, lab::specialF32q(c.rng));
                lab::quietF32(parts, 0x34 * p + 0x0C + 4 * k);
            }
        lab::Both(c, sc, 0, [&] { return original(self, i1, i2); }, [&] { return h2::impl::ConstrainedParticleSystem_GetDistance(self, nullptr, i1, i2); });
    }
}
