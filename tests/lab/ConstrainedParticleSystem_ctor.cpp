// Differential test: ConstrainedParticleSystem copy constructor (0x004D8FC0) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_ctor.cpp"

LAB_TEST(0x004D8FC0, 201, ConstrainedParticleSystem_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004D8FC0;
    alignas(16) uint8_t self[0x80], src[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::Both(c, sc, 0, [&] { return original(self, src); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ConstrainedParticleSystem_ctor(self, nullptr, src); });
    }
}
