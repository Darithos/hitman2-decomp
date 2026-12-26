// Differential test: FUN_005ec510 (0x005EC510, __stdcall(dst, src), RET 8, 22 dwords copied pair by pair, EAX = src[0x6C]) against the original code. No calls, no globals.
// dst and src are random blocks (post-state compared in full); one case in four makes the two records overlap in ONE block (the pair-by-pair read/write order then matters).
#include "lab.h"
#include "../../src/engine/FUN_005ec510.cpp"

LAB_TEST(0x005EC510, 142, FUN_005ec510) {
    typedef uint32_t(__stdcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EC510;
    alignas(16) uint8_t dstb[0x100];
    alignas(16) uint8_t srcb[0x100];
    lab::Scene sc;
    sc.add(dstb, sizeof dstb);
    sc.add(srcb, sizeof srcb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dstb, sizeof dstb);
        lab::fill(c.rng, srcb, sizeof srcb);
        void* dst = dstb;
        void* src = srcb;
        if ((i & 3) == 3) { src = dstb + 4 * c.rng.below(40); }                      // overlapping records inside the dst block
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); },
                  [&] { return h2::impl::FUN_005ec510(0, 0, dst, src); });
    }
}
