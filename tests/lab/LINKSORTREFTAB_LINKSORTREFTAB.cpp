// Differential test: LINKSORTREFTAB_LINKSORTREFTAB (0x005AF5A0, __thiscall(count, size), RET 8) against the original code: a pure field-initialising constructor (no calls, no globals). The object
// block is filled with random bytes first (every field the constructor does not write must stay equal), count / size are drawn from boundary values (<= 0, 1, 2, negative, huge: the
// signed clamp and the wrapping imul) and from random 32-bit values. EAX = this, compared in full.
#include "lab.h"
#include "../../src/engine/LINKSORTREFTAB_LINKSORTREFTAB.cpp"

LAB_TEST(0x005AF5A0, 77, LINKSORTREFTAB_LINKSORTREFTAB) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, int32_t);
    const Fn original = (Fn)0x005AF5A0;
    alignas(16) uint8_t self[0x48];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const int32_t kB[] = {0, 1, 2, -1, -2, 3, 0x7FFFFFFF, (int32_t)0x80000000, 100, 0x10000, (int32_t)0xFFFFFFFC};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t a = (i % 3 == 0) ? (int32_t)c.rng.u32() : kB[c.rng.below(sizeof kB / sizeof kB[0])];
        int32_t b = (i % 5 == 0) ? (int32_t)c.rng.u32() : kB[c.rng.below(sizeof kB / sizeof kB[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::LINKSORTREFTAB_LINKSORTREFTAB(self, nullptr, a, b); });
    }
}
