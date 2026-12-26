// Differential test: FUN_005dc4d0 (0x005DC4D0, __thiscall, one stack argument, RET 4) against the original code: [this] = [this] / *a1 (signed 32-bit idiv, truncating), EAX = the quotient.
// Special values (0, 1, -1, INT_MIN, INT_MAX, small, random) for both operands; the faulting inputs (divisor 0, INT_MIN / -1) are NOT driven (they raise a hardware exception in the original as
// well as in ours): the divisor is forced to 1 when it would be 0, and the dividend to INT_MIN+1 for INT_MIN / -1. a1 sometimes aliases this (quotient 1; a zero cell is made 7 first).
#include "lab.h"
#include "../../src/engine/FUN_005dc4d0.cpp"

LAB_TEST(0x005DC4D0, 16, FUN_005dc4d0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005DC4D0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arg[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    static const uint32_t sp[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 2u, 3u, 0xFFFFFFFEu, 7u, 0x10000u};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        if (c.rng.below(2) == 0) lab::put32(self, 0, sp[c.rng.below(sizeof sp / sizeof sp[0])]);
        if (c.rng.below(2) == 0) lab::put32(arg, 0, sp[c.rng.below(sizeof sp / sizeof sp[0])]);
        if (c.rng.below(4) == 0) lab::put32(arg, 0, c.rng.below(40) - 20u);          // small divisors
        const bool alias = c.rng.below(6) == 0;
        uint8_t* a1 = alias ? self : arg;
        if (lab::get32(a1, 0) == 0u) lab::put32(a1, 0, 7u);
        if (lab::get32(a1, 0) == 0xFFFFFFFFu && lab::get32(self, 0) == 0x80000000u) lab::put32(self, 0, 0x80000001u);
        if (alias && lab::get32(self, 0) == 0x80000000u) { /* INT_MIN / INT_MIN = 1: fine */ }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dc4d0(self, nullptr, (uint32_t)(uintptr_t)a1); });
    }
}
