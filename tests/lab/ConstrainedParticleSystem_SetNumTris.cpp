// Differential test: ConstrainedParticleSystem_SetNumTris (0x004D8F90) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetNumTris.cpp"

LAB_TEST(0x004D8F90, 10, ConstrainedParticleSystem_SetNumTris) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D8F90;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t arg = c.rng.u32();
        if (i % 7 == 0) arg = 0;
        if (i % 7 == 1) arg = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ConstrainedParticleSystem_SetNumTris(self, nullptr, arg); });
    }
}
