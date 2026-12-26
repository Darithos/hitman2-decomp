// Differential test: FUN_005c2080 (0x005C2080, copy 9 dwords EDX -> ECX with `rep movsd`) against the original code. A true register convention (ECX = dst, EDX = src), plain RET, no EAX result (void: the original never
// writes EAX). Source and destination live in one block; the destination is a separate area in most cases and overlaps the source (dst = src +-4, +-8, +-16 bytes, equal) in some, so the forward one-dword-at-a-time
// behaviour of the string instruction is compared, not just a memmove. The 0x100-byte block is compared after the call.
#include "lab.h"
#include "../../src/engine/FUN_005c2080.cpp"

LAB_TEST(0x005C2080, 16, FUN_005c2080) {
    typedef void(__fastcall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C2080;
    alignas(16) uint8_t blk[0x100];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* src = blk + 0x40;
        uint8_t* dst = blk + 0xB0;
        switch (c.rng.below(8)) {
            case 0: dst = src; break;
            case 1: dst = src + 4; break;
            case 2: dst = src - 4; break;
            case 3: dst = src + 8; break;
            case 4: dst = src - 8; break;
            case 5: dst = src + 16; break;
            case 6: dst = src - 16; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { original(dst, src); }, [&] { h2::impl::FUN_005c2080(dst, src); });
    }
}
