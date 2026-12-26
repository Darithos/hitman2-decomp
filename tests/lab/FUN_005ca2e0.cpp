// Differential test: FUN_005ca2e0 (0x005CA2E0) against the original code (__thiscall, one stack argument, RET 4): d = (int)[a+0x48]; d < 0 -> 0, else [this+0xC] + d.
// d is driven through negative / 0 / positive / INT_MIN / INT_MAX; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca2e0.cpp"

LAB_TEST(0x005CA2E0, 24, FUN_005ca2e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA2E0;
    alignas(16) uint8_t self[0x20], arg[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    static const uint32_t special[5] = {0u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 1u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        if (c.rng.below(3) == 0) lab::put32(arg, 0x48, special[c.rng.below(5)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca2e0(self, nullptr, arg); });
    }
}
