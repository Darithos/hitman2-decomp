// Differential test: FUN_005c3b60 (0x005C3B60, vec2 subtract in place) against the original code. A true register convention (ECX = dst, EDX = src), plain RET, no EAX result (void: the original never writes EAX).
// The four floats are driven through special patterns (zeros, +-1, denormal, huge, NaNs incl. signalling, infinities) and random bits; the stored bits are compared through the post-state. dst may alias src (x - x) and
// overlap it by one float. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "../../src/engine/FUN_005c3b60.cpp"

LAB_TEST(0x005C3B60, 16, FUN_005c3b60) {
    typedef void(__fastcall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C3B60;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* d = blk + 0x08;
        uint8_t* s = blk + 0x20;
        switch (c.rng.below(6)) {
            case 0: s = d; break;
            case 1: s = d + 4; break;
            case 2: s = d - 4; break;
            default: break;
        }
        for (int k = 0; k < 8; ++k) lab::put32(blk, 8 + k * 4, lab::specialF32(c.rng));
        for (int k = 0; k < 2; ++k) lab::put32(blk, 0x20 + k * 4, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { original(d, s); }, [&] { h2::impl::FUN_005c3b60(d, s); });
    }
}
