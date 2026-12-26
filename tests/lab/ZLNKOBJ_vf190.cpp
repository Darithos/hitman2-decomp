// Differential test: ZLNKOBJ_vf190 (0x0047D160) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf190.cpp"

LAB_TEST(0x0047D160, 37, ZLNKOBJ_vf190) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0047D160;
    alignas(16) uint8_t obj[0x40], recs[8 * 24 + 8], target[8][0x20];
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(obj, 0x1C, recs);
        for (uint32_t r = 0; r < 8; ++r) {
            lab::fill(c.rng, target[r], sizeof target[r]);
            if (c.rng.below(4) == 0) lab::put32(recs, r * 24 + 0x14, 0); else lab::putp(recs, r * 24 + 0x14, target[r]);
            if (c.rng.coin()) recs[r * 24 + 4] &= ~3;
        }
        const int32_t idx = (int32_t)c.rng.below(8);
        const uint32_t o = lab::Orig(c, [&] { return original(obj, idx); });
        const uint32_t m = h2::impl::ZLNKOBJ_vf190(obj, nullptr, idx);
        c.eq32(o, m, "return");
    }
}
