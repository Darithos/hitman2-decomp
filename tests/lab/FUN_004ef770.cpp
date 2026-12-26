// Differential test: FUN_004ef770 (0x004EF770) against the original code. Plain RET, no argument, reads no register; returns the ADDRESS 0x0068C2D8 (the global itself is never accessed,
// so no fixture). The registers the original ignores are random: the result must not depend on them.
#include "lab.h"
#include "../../src/engine/FUN_004ef770.cpp"

LAB_TEST(0x004EF770, 6, FUN_004ef770) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EF770;
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(blk); }, [&] { return h2::impl::FUN_004ef770(blk, nullptr); });
    }
}
