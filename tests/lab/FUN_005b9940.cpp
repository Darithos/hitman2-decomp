// Differential test: FUN_005b9940 (0x005B9940, __thiscall, one stack argument, RET 4) against the original code: EAX = [this+0x217] ? -1 : 0, then [this+0x217] = (arg < 0). The flag byte
// is 0 / 1 / random, the argument random / 0 / INT_MIN / -1 / 1; full EAX and the post-state are compared.
#include "lab.h"
#include "../../src/engine/FUN_005b9940.cpp"

LAB_TEST(0x005B9940, 40, FUN_005b9940) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005B9940;
    alignas(16) uint8_t self[0x220];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t edge[] = {0u, 0x80000000u, 0xFFFFFFFFu, 1u, 0x7FFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(3)) {
            case 0: self[0x217] = 0; break;
            case 1: self[0x217] = 1; break;
            default: break;
        }
        const int32_t v = (int32_t)(c.rng.coin() ? c.rng.u32() : edge[c.rng.below(5)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005b9940(self, nullptr, v); });
    }
}
