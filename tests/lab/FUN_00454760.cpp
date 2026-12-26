// Differential test: FUN_00454760 (0x00454760) against the original code: __thiscall, one stack argument (RET 4): if (src != this) *this = *src; EAX = this.
// The source is a second block, or `this` itself (the compare path that stores nothing); the full EAX and both blocks are compared.
#include "lab.h"
#include "../../src/engine/FUN_00454760.cpp"

LAB_TEST(0x00454760, 17, FUN_00454760) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00454760;
    alignas(16) uint8_t blk[2][0x20];
    lab::Scene sc;
    sc.add(blk[0], sizeof blk[0]);
    sc.add(blk[1], sizeof blk[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk[0], sizeof blk[0]);
        lab::fill(c.rng, blk[1], sizeof blk[1]);
        void* const self = blk[c.rng.u32() & 1] + 4 * c.rng.below(4);
        const void* src;
        switch (c.rng.below(4)) {
            case 0: src = self; break;                                   // src == this: nothing is stored
            case 1: src = blk[0] + 4 * c.rng.below(4); break;
            default: src = blk[1] + 4 * c.rng.below(4); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_00454760(self, nullptr, src); });
    }
}
