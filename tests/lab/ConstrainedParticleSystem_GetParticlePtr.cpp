// Differential test: ConstrainedParticleSystem_GetParticlePtr (0x004D8EC0) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_GetParticlePtr.cpp"

LAB_TEST(0x004D8EC0, 4, ConstrainedParticleSystem_GetParticlePtr) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D8EC0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) lab::put32(self, 0xF, 0);
        if (i % 7 == 1) lab::put32(self, 0xF, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_GetParticlePtr(self, nullptr); });
    }
}
