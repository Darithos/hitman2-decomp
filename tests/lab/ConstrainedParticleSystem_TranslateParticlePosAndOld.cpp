// Differential test: ConstrainedParticleSystem::TranslateParticlePosAndOld (0x004DF4E0) against the original code. Signalling NaNs are excluded
// (see specialF32q in lab.h). EAX (= index * 0x34, untouched by the x87 code) is compared in full; in some cases the index is a random 32-bit value so
// the multiplication wraps (the array base pointer in self+0x0F is then chosen so that the vectors still lie in record `slot` of `parts`).
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_TranslateParticlePosAndOld.cpp"

LAB_TEST(0x004DF4E0, 104, ConstrainedParticleSystem_TranslateParticlePosAndOld) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*);
    const Fn original = (Fn)0x004DF4E0;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6], delta[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(delta, sizeof delta);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, delta, sizeof delta);
        lab::putp(self, 0x0F, parts);
        int32_t index = (int32_t)c.rng.below(6);
        uint32_t slot = (uint32_t)index;                           // the record that is really written
        if (c.rng.below(4) == 0) {
            index = (int32_t)c.rng.u32();
            slot = c.rng.below(6);
            lab::put32(self, 0x0F, (uint32_t)(uintptr_t)parts + 0x34 * slot - (uint32_t)index * 0x34u);
        }
        for (int k = 0; k < 6; ++k) {
            const uint32_t m = c.rng.below(3);
            if (m == 0) lab::putF(parts, 0x34 * slot + 0x0C + 4 * k, c.rng.f(-100.0f, 100.0f));
            else if (m == 1) lab::put32(parts, 0x34 * slot + 0x0C + 4 * k, lab::specialF32q(c.rng));
        }
        for (int k = 0; k < 3; ++k) {
            if (c.rng.coin()) lab::putF(delta, 4 * k, c.rng.f(-100.0f, 100.0f)); else lab::put32(delta, 4 * k, lab::specialF32q(c.rng));
        }
        for (int k = 0; k < 6; ++k) lab::quietF32(parts, 0x34 * slot + 0x0C + 4 * k);
        for (int k = 0; k < 3; ++k) lab::quietF32(delta, 4 * k);
        const uint8_t* d = delta;
        switch (c.rng.below(8)) {                                  // delta overlapping the vectors: all reads happen before the stores
            case 0: d = parts + 0x34 * slot + 0x0C; break;
            case 1: d = parts + 0x34 * slot + 0x18; break;
            case 2: d = parts + 0x34 * slot + 0x10; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, index, d); }, [&] { return h2::impl::ConstrainedParticleSystem_TranslateParticlePosAndOld(self, nullptr, index, d); });
    }
}
