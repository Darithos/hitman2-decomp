// Differential test: REFTAB_REFTAB (0x005ADE50, a constructor: __thiscall, two stack arguments, RET 8, EAX = this). The element count is driven around the signed clamp (negative, 0, 1, 2, INT_MIN,
// INT_MAX, random) and the extra-words argument around the `inc` wrap (-1, INT_MAX, random); the 32-bit product, every field written and EAX (compared in full) must match.
#include "lab.h"
#include "../../src/engine/REFTAB_REFTAB.cpp"

LAB_TEST(0x005ADE50, 57, REFTAB_REFTAB) {
    typedef void*(__thiscall * Fn)(void*, int32_t, int32_t);
    const Fn original = (Fn)0x005ADE50;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const int32_t edge[] = {0, 1, 2, -1, -2, 0x7FFFFFFF, (int32_t)0x80000000, 0x10000, 0x20, 3, 8};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int32_t n = (c.rng.below(3) == 0) ? (int32_t)c.rng.u32() : edge[c.rng.below(sizeof edge / sizeof edge[0])];
        const int32_t extra = (c.rng.below(3) == 0) ? (int32_t)c.rng.u32() : edge[c.rng.below(sizeof edge / sizeof edge[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n, extra); }, [&] { return h2::impl::REFTAB_REFTAB(self, nullptr, n, extra); });
    }
}
