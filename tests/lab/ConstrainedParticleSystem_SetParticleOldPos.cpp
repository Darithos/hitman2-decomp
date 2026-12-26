// Differential test: ConstrainedParticleSystem::SetParticleOldPos (0x004DF490) against the original code. EAX (= &rec[0x18], a pointer into `parts`; the
// original and ours run on the same buffers, so the pointers are compared by value) is compared in full.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticleOldPos.cpp"

LAB_TEST(0x004DF490, 37, ConstrainedParticleSystem_SetParticleOldPos) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*);
    const Fn original = (Fn)0x004DF490;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(src, sizeof src);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(self, 0x0F, parts);
        const int32_t index = (int32_t)c.rng.below(6);
        const uint8_t* s = src;
        switch (c.rng.below(6)) {                                  // source overlapping the destination: later reads see earlier stores
            case 0: s = parts + 0x34 * index + 0x1C; break;
            case 1: s = parts + 0x34 * index + 0x14; break;
            case 2: s = parts + 0x34 * index + 0x19; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, index, s); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ConstrainedParticleSystem_SetParticleOldPos(self, nullptr, index, s); });
    }
}
