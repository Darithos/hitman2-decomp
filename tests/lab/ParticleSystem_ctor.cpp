// Differential test: ParticleSystem_ctor (0x004D8E30) against the original code.
#include "lab.h"
#include "../../src/engine/ParticleSystem_ctor.cpp"

LAB_TEST(0x004D8E30, 9, ParticleSystem_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D8E30;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ParticleSystem_ctor(self, nullptr); });
    }
}
