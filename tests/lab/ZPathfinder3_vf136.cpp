// Differential test: ZPathfinder3_vf136 (0x0059C380) against the original code.
#include "lab.h"
#include "../../src/engine/ZPathfinder3_vf136.cpp"

LAB_TEST(0x0059C380, 104, ZPathfinder3_vf136) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, uint32_t, const void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059C380;
    alignas(16) uint8_t self[0x20], obj[0x50], dst[0x20], flag[0x10], s2[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(dst, sizeof dst);
    sc.add(flag, sizeof flag);
    sc.add(s2, sizeof s2);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, flag, sizeof flag);
        lab::fill(c.rng, s2, sizeof s2);
        lab::putp(self, 0x04, dst);
        const uint32_t key = c.rng.u32();
        if (c.rng.below(4) != 0) lab::put32(self, 0x08, lab::get32(obj, 0x37) - key - 1);     // sequence numbers match
        if (c.rng.below(3) == 0) lab::put32(flag, 0, 0);                                      // flag clear: false even when the sequence matches
        const uint8_t* src = s2;
        switch (c.rng.below(8)) {                                  // source overlapping the destination record: later reads see earlier stores
            case 0: src = dst; break;
            case 1: src = dst + 2; break;
            case 2: src = dst - 6; break;
            default: break;
        }
        const uint32_t a3 = c.rng.u32(), a5 = c.rng.u32(), word = c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(self, obj, flag, a3, src, a5, key, word); },
                  [&] { return (uint32_t)h2::impl::ZPathfinder3_vf136(self, nullptr, obj, flag, a3, src, a5, key, word); });
    }
}
