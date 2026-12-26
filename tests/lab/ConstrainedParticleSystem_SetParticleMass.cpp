// Differential test: ConstrainedParticleSystem::SetParticleMass (0x004D8F50) against the original code. Only quiet NaNs are used (FLD/FSTP quiets a
// signalling NaN; a plain float copy does not). EAX (= index * 0x34) is compared in full; in some cases the index is a random 32-bit value so the
// multiplication wraps (the array base pointer in self+0x0F is then chosen so that the store still lands inside `parts`).
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticleMass.cpp"

LAB_TEST(0x004D8F50, 21, ConstrainedParticleSystem_SetParticleMass) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, uint32_t);
    const Fn original = (Fn)0x004D8F50;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::putp(self, 0x0F, parts);
        int32_t index = (int32_t)c.rng.below(6);
        if (c.rng.below(4) == 0) {                                 // any index (negative, huge): EAX = index*0x34 wraps mod 2^32, the array base is
            index = (int32_t)c.rng.u32();                          // moved so that base + index*0x34 is again record `slot` of `parts`
            const uint32_t slot = c.rng.below(6);
            lab::put32(self, 0x0F, (uint32_t)(uintptr_t)parts + 0x34 * slot - (uint32_t)index * 0x34u);
        }
        uint32_t mass = lab::specialF32q(c.rng);
        if (c.rng.coin()) { const float f = c.rng.f(-100.0f, 100.0f); memcpy(&mass, &f, 4); }
        lab::Both(c, sc, 0, [&] { return original(self, index, mass); }, [&] { return h2::impl::ConstrainedParticleSystem_SetParticleMass(self, nullptr, index, mass); });
    }
}
