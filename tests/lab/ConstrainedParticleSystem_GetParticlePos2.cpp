// Differential test: ConstrainedParticleSystem::GetParticlePos2 (0x004DF600) against the original code.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_GetParticlePos2.cpp"

LAB_TEST(0x004DF600, 39, ConstrainedParticleSystem_GetParticlePos2) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*);      // EAX: the third dword of the triple, as loaded (compared in full)
    const Fn original = (Fn)0x004DF600;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0x0F, parts);
        const int32_t index = (int32_t)c.rng.below(6);
        uint8_t* o = out;
        switch (c.rng.below(6)) {                                  // output overlapping the source triple: later reads see earlier stores
            case 0: o = parts + 0x34 * index + 0x10; break;
            case 1: o = parts + 0x34 * index + 0x08; break;
            case 2: o = parts + 0x34 * index + 0x0E; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, index, o); }, [&] { return h2::impl::ConstrainedParticleSystem_GetParticlePos2(self, nullptr, index, o); });
    }
}
