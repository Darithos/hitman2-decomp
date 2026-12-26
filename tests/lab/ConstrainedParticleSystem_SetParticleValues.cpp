// Differential test: ConstrainedParticleSystem::SetParticleValues (0x004D8F00) against the original code. EAX (= &rec2[0x24], the pointer built from the
// SECOND read of the array pointer) is compared in full; cases 4/5 make the first copy overwrite the array pointer so that the second read differs.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticleValues.cpp"

LAB_TEST(0x004D8F00, 68, ConstrainedParticleSystem_SetParticleValues) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*, const void*);
    const Fn original = (Fn)0x004D8F00;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6], parts2[0x34 * 6], va[0x10], vb[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(parts2, sizeof parts2);
    sc.add(va, sizeof va);
    sc.add(vb, sizeof vb);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, parts2, sizeof parts2);
        lab::fill(c.rng, va, sizeof va);
        lab::fill(c.rng, vb, sizeof vb);
        lab::putp(self, 0x0F, parts);
        const int32_t index = (int32_t)c.rng.below(6);
        const uint8_t* v1 = va;
        const uint8_t* v2 = vb;
        void* obj = self;
        switch (c.rng.below(8)) {                                  // vectors that overlap the record being written: later reads see earlier stores
            case 0: v1 = parts + 0x34 * index + 0x0C; break;
            case 1: v2 = parts + 0x34 * index + 0x24; break;
            case 2: v2 = parts + 0x34 * index + 0x0C; break;
            case 3: v2 = parts + 0x34 * index + 0x1E; break;
            case 4:
            case 5: {                                              // the array pointer field lies INSIDE the first destination (rec+0x0C+4j): the first
                const uint32_t j = c.rng.below(3);                 // copy replaces it with v1[j] (= parts2), the second read then sees parts2
                const uint32_t field = (uint32_t)(uintptr_t)parts + 0x34 * (uint32_t)index + 0x0C + 4 * j;
                obj = (void*)(uintptr_t)(field - 0x0F);
                lab::putp(obj, 0x0F, parts);
                lab::put32(va, 4 * j, (uint32_t)(uintptr_t)parts2);
                break;
            }
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(obj, index, v1, v2); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ConstrainedParticleSystem_SetParticleValues(obj, nullptr, index, v1, v2); });
    }
}
