// Differential test: FUN_005f9b50 (0x005F9B50) against the original code: ([a+0x24] / [a+0xC]) / [a+0x1C] with `a` the stack argument (RET 4; ECX is overwritten, never read). The divisors are
// kept non-zero (a zero divisor raises #DE in the original; the lab does not drive it), small and large values both appear; the original is called with a junk ECX (the receiver is
// irrelevant). EAX = the quotient is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005f9b50.cpp"

LAB_TEST(0x005F9B50, 20, FUN_005f9b50) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005F9B50;
    alignas(16) uint8_t a[0x30];
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, other, sizeof other);
        uint32_t d1 = c.rng.u32(), d2 = c.rng.u32();
        switch (c.rng.below(4)) { case 0: d1 = 1 + c.rng.below(16); break; case 1: d1 = 1; break; default: break; }
        switch (c.rng.below(4)) { case 0: d2 = 1 + c.rng.below(16); break; case 1: d2 = 1; break; default: break; }
        if (d1 == 0) d1 = 3;
        if (d2 == 0) d2 = 7;
        lab::put32(a, 0xC, d1);
        lab::put32(a, 0x1C, d2);
        if (c.rng.below(4) == 0) lab::put32(a, 0x24, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(other, a); }, [&] { return h2::impl::FUN_005f9b50(other, nullptr, a); });
    }
}
