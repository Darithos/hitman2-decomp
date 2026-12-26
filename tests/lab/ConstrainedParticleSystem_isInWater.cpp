// Differential test: ConstrainedParticleSystem_isInWater (0x004D8F70) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ConstrainedParticleSystem_isInWater.cpp"

LAB_TEST(0x004D8F70, 4, ConstrainedParticleSystem_isInWater) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004D8F70);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 5 == 0) lab::put32(self, 0x08, 0);
        if (i % 5 == 1) self[0x08] = 0xFF;
        const uint32_t k = c.rng.u32();                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_isInWater(self, k); });
    }
}
