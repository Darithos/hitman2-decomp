// Differential test: ZLNKOBJ_vf191 (0x0047D140) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf191.cpp"

LAB_TEST(0x0047D140, 21, ZLNKOBJ_vf191) {
    typedef bool(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0047D140;
    alignas(16) uint8_t obj[0x40], recs[8 * 24 + 8];
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(obj, 0x1C, recs);
        const int32_t idx = (int32_t)c.rng.below(8);
        if (c.rng.coin()) recs[idx * 24 + 4] &= ~3;                                // flags byte often has neither bit
        const bool o = lab::Orig(c, [&] { return original(obj, idx); });
        const bool m = h2::impl::ZLNKOBJ_vf191(obj, nullptr, idx);
        c.eq32(o, m, "return");
    }
}
