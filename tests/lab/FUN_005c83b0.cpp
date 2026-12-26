// Differential test: FUN_005c83b0 (0x005C83B0, index of the highest set bit of ECX, 31 for negative values) against the original code. A free function with ECX as its only input (EDX is clobbered),
// plain RET; EAX = the bit index in full. Every bit position is driven (a single set bit, random lower bits below it), plus negative values and 1; the value 0 hangs the original (not driven).
#include "lab.h"
#include "../../src/engine/FUN_005c83b0.cpp"

LAB_TEST(0x005C83B0, 24, FUN_005c83b0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t);
    const Fn original = (Fn)0x005C83B0;
    lab::Scene sc;
    alignas(16) uint8_t dummy[16];
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 6000; ++i) {
        uint32_t v;
        switch (c.rng.below(4)) {
            case 0: v = 1u << c.rng.below(32); break;                                   // a single bit (incl. bit 31 = negative)
            case 1: { const uint32_t b = c.rng.below(32); v = (1u << b) | (c.rng.u32() & ((1u << b) - 1u)); break; }   // highest bit b, random below
            case 2: v = 0x80000000u | c.rng.u32(); break;                               // negative
            default: v = c.rng.u32(); break;
        }
        if (v == 0) v = 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(v); }, [&] { return h2::impl::FUN_005c83b0(v, nullptr); });
    }
}
