// Differential test: FUN_005c39d0 (0x005C39D0, 2x2 matrix * vec2 in place) against the original code. A true register convention (ECX = vec2, EDX = 2x2 matrix), plain RET, no EAX result (void: the original never
// writes EAX). The six floats are driven through special patterns (zeros, +-1, denormal, huge, NaNs incl. signalling, infinities) and random bits; the stored bits are compared through the post-state. The vector may
// overlap the matrix (vec at matrix+0, +4, +8, +12, +16 or in place of it) so the order of the reads relative to the first store is observable. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "../../src/engine/FUN_005c39d0.cpp"

LAB_TEST(0x005C39D0, 32, FUN_005c39d0) {
    typedef void(__fastcall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C39D0;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* m = blk + 0x10;
        uint8_t* v = blk + 0x30;
        if (c.rng.below(3) == 0) v = m + 4 * c.rng.below(5);
        for (int k = 0; k < 4; ++k) lab::put32(m, k * 4, lab::specialF32(c.rng));
        lab::put32(v, 0, lab::specialF32(c.rng));
        lab::put32(v, 4, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { original(v, m); }, [&] { h2::impl::FUN_005c39d0(v, m); });
    }
}
