// Differential test: ZPathfinder3_vf134 (0x0059C280) against the original code.
#include "lab.h"
#include "../../src/engine/ZPathfinder3_vf134.cpp"

LAB_TEST(0x0059C280, 96, ZPathfinder3_vf134) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, const void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059C280;
    alignas(16) uint8_t self[0x20], obj[0x50], dst[0x20], s1[0x10], s2[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(dst, sizeof dst);
    sc.add(s1, sizeof s1);
    sc.add(s2, sizeof s2);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, s1, sizeof s1);
        lab::fill(c.rng, s2, sizeof s2);
        lab::putp(self, 0x04, dst);
        const uint32_t key = c.rng.u32();
        if (c.rng.coin()) lab::put32(self, 0x08, lab::get32(obj, 0x37) - key - 1);     // sequence numbers match
        const uint8_t* a2 = s1;
        const uint8_t* a3 = s2;
        switch (c.rng.below(8)) {                                  // sources overlapping the destination record: later reads see earlier stores
            case 0: a2 = dst; break;
            case 1: a3 = dst; break;
            case 2: a3 = dst + 2; break;
            case 3: a3 = dst - 6; break;
            default: break;
        }
        const uint32_t a4 = c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(self, obj, a2, a3, a4, key); }, [&] { return (uint32_t)h2::impl::ZPathfinder3_vf134(self, nullptr, obj, a2, a3, a4, key); });
    }
}
