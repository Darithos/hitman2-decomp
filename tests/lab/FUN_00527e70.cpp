// Differential test: FUN_00527e70 (0x00527E70, RET 0xC, no ECX) against the original. Three output pointers a, b, c: a block is filled with random bytes and the pointers are placed at random
// dword offsets inside it, so overlaps happen (equal pointers, a+4 == b ...): the later store wins, the stores keep the original's order. EAX = c, compared in full; the whole block is the post-state.
#include "lab.h"
#include "../../src/engine/FUN_00527e70.cpp"

LAB_TEST(0x00527E70, 61, FUN_00527e70) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00527E70;
    alignas(16) uint8_t blk[0x60];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* a = blk + 4 * c.rng.below(8);
        uint8_t* b = (i % 4 == 0) ? a : blk + 4 * c.rng.below(8) + 0x20;
        uint8_t* cc = (i % 5 == 0) ? a + 4 * c.rng.below(3) : (i % 5 == 1) ? b + 4 * c.rng.below(3) : blk + 4 * c.rng.below(8) + 0x40;
        if (i % 7 == 0) b = a + 4 * c.rng.below(3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, cc); },
                  [&] { return h2::impl::FUN_00527e70((void*)0x12345678, (void*)0x9ABCDEF0, a, b, cc); });
    }
}
