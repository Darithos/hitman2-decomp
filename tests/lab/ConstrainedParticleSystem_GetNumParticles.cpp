// Differential test: ConstrainedParticleSystem_GetNumParticles (0x004D8EF0) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_GetNumParticles.cpp"

LAB_TEST(0x004D8EF0, 4, ConstrainedParticleSystem_GetNumParticles) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D8EF0;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) lab::put32(self, 0x28, 0);
        if (i % 7 == 1) lab::put32(self, 0x28, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_GetNumParticles(self, nullptr); });
    }
}
