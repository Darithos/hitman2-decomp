// Differential test: ConstrainedParticleSystem::SetParticlePos2 (0x004DF5A0) against the original code. EAX (= the dword pos[2] as read by the LAST
// load of the third copy, after rec+0x00/+0x04 were stored) is compared in full; cases 4/5 put pos[2] on rec+0x00 / rec+0x04 so that this late read
// returns an already-overwritten value.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticlePos2.cpp"

LAB_TEST(0x004DF5A0, 87, ConstrainedParticleSystem_SetParticlePos2) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*);
    const Fn original = (Fn)0x004DF5A0;
    alignas(16) uint8_t self[0x40], parts[0x34 * 6], pos[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(pos, sizeof pos);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, pos, sizeof pos);
        lab::putp(self, 0x0F, parts);
        int32_t index = (int32_t)c.rng.below(6);
        const uint8_t* p = pos;
        switch (c.rng.below(8)) {                                  // pos overlapping the record: later reads see earlier stores
            case 0: p = parts + 0x34 * index + 0x0C; break;
            case 1: p = parts + 0x34 * index + 0x18; break;
            case 2: p = parts + 0x34 * index + 0x04; break;
            case 3: p = parts + 0x34 * index + 0x10; break;
            case 4: if (index == 0) index = 1; p = parts + 0x34 * index - 0x08; break;     // pos[2] = rec+0x00
            case 5: if (index == 0) index = 1; p = parts + 0x34 * index - 0x04; break;     // pos[2] = rec+0x04
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, index, p); }, [&] { return h2::impl::ConstrainedParticleSystem_SetParticlePos2(self, nullptr, index, p); });
    }
}
