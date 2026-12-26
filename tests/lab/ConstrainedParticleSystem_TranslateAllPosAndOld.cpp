// Differential test: ConstrainedParticleSystem::TranslateAllPosAndOld (0x004E0D00) against the original code. Signalling NaNs are excluded
// (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_TranslateAllPosAndOld.cpp"

LAB_TEST(0x004E0D00, 116, ConstrainedParticleSystem_TranslateAllPosAndOld) {
    typedef void*(__thiscall * Fn)(void*, const void*);               // EAX: array pointer (no particle) or array + 0x18 + 0x34 * n (compared in full)
    const Fn original = (Fn)0x004E0D00;
    alignas(16) uint8_t self[0x40], parts[0x34 * 5], delta[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(delta, sizeof delta);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, delta, sizeof delta);
        lab::putp(self, 0x0F, parts);
        int32_t n = (int32_t)c.rng.below(6);                        // 0 .. 5 particles
        if (c.rng.below(8) == 0) n = -(int32_t)c.rng.below(3);       // zero / negative: signed compare
        lab::put32(self, 0x28, (uint32_t)n);
        for (int p = 0; p < 5; ++p)
            for (int k = 0; k < 6; ++k) {
                const uint32_t m = c.rng.below(8);
                if (m < 6) lab::putF(parts, 0x34 * p + 0x0C + 4 * k, c.rng.f(-100.0f, 100.0f));
                else lab::put32(parts, 0x34 * p + 0x0C + 4 * k, lab::specialF32q(c.rng));
                lab::quietF32(parts, 0x34 * p + 0x0C + 4 * k);
            }
        for (int k = 0; k < 3; ++k) { if (c.rng.below(6) != 0) lab::putF(delta, 4 * k, c.rng.f(-100.0f, 100.0f)); else lab::put32(delta, 4 * k, lab::specialF32q(c.rng)); lab::quietF32(delta, 4 * k); }
        const uint8_t* d = delta;
        if (c.rng.below(8) == 0) d = parts + 0x34 * c.rng.below(5) + 0x0C;     // delta inside the particle array: it is read afresh for each particle
        lab::Both(c, sc, 0, [&] { return original(self, d); }, [&] { return h2::impl::ConstrainedParticleSystem_TranslateAllPosAndOld(self, nullptr, d); });
    }
}
