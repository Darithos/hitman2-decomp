// Differential test: FUN_005b9c00 (0x005B9C00, __stdcall one pointer argument, RET 4, no calls, no globals) against the original code. The block holds four input dwords at +0..+0xC
// (0, 1, a power of two, a value shifted left by a random count, fully random), the outputs at +0x10.. (trailing-zero counts) and +0x20.. (bit-length derived). EAX is compared in full (0).
#include "lab.h"
#include "../../src/engine/FUN_005b9c00.cpp"

LAB_TEST(0x005B9C00, 83, FUN_005b9c00) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005B9C00;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        for (uint32_t k = 0; k < 4; ++k) {
            uint32_t v;
            switch (c.rng.below(6)) {
                case 0: v = 0; break;
                case 1: v = 1; break;
                case 2: v = 1u << c.rng.below(32); break;
                case 3: v = (c.rng.u32() | 1u) << c.rng.below(32); break;
                case 4: v = 0x80000000u; break;
                default: v = c.rng.u32(); break;
            }
            lab::put32(blk, 4 * k, v);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(blk); }, [&] { return h2::impl::FUN_005b9c00(nullptr, nullptr, blk); });
    }
}
