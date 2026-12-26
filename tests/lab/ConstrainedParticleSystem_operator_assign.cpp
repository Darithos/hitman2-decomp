// Differential test: ConstrainedParticleSystem::operator= (0x004D9090) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_operator_assign.cpp"

LAB_TEST(0x004D9090, 189, ConstrainedParticleSystem_operator_assign) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004D9090;
    alignas(16) uint8_t self[0x80], src[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint8_t* s = src;
        if (c.rng.below(8) == 0) s = self;                         // self assignment
        lab::Both(c, sc, 0, [&] { return original(self, s); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ConstrainedParticleSystem_operator_assign(self, nullptr, s); });
    }
}
