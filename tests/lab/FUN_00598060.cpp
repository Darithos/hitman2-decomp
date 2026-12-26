// Differential test: FUN_00598060 (0x00598060, one stack argument, RET 4) against the original code: this[0] = src[0] ; this[8] = src[8] ; EAX = src[8] (as loaded after the first store).
// `this` and `src` live in ONE arena block at random relative offsets (src before, inside or after this: overlapping copies check the access order) as well as in separate blocks.
#include "lab.h"
#include "../../src/engine/FUN_00598060.cpp"

LAB_TEST(0x00598060, 17, FUN_00598060) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00598060;
    alignas(16) uint8_t arena[0x80];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* self = arena + 0x20;
        uint8_t* src;
        switch (c.rng.below(4)) {
            case 0: src = self; break;                                          // same object
            case 1: src = self + (int)c.rng.below(25) - 12; break;              // overlapping (src+8 == self+0 and similar)
            case 2: src = self - 8; break;                                      // src+8 == self: the second read sees the first store
            default: src = arena + c.rng.below(0x40); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_00598060(self, nullptr, src); });
    }
}
