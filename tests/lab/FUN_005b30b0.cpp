// Differential test: FUN_005b30b0 (0x005B30B0) against the original code. Register convention: ECX = n (signed), no stack argument, plain RET; EAX = 0x006B6A30 (the buffer ADDRESS) on
// every path, compared in full. The global scratch buffer 0x006B6A30 is declared over 0x100 bytes (random each case, compared afterwards); n covers INT_MIN, negatives, 0, 1..0xFF
// (all residues mod 4 and the maximum that fits the declared region).
#include "lab.h"
#include "../../src/engine/FUN_005b30b0.cpp"

LAB_TEST(0x005B30B0, 62, FUN_005b30b0) {
    typedef uint32_t(__fastcall * Fn)(int32_t);
    const Fn original = (Fn)0x005B30B0;
    lab::Scene sc;
    sc.global(0x006B6A30, 0x100);
    for (int i = 0; i < 5000; ++i) {
        sc.randomizeGlobals(c.rng);
        int32_t n;
        switch (c.rng.below(8)) {
        case 0: n = (int32_t)0x80000000; break;
        case 1: n = -1 - (int32_t)c.rng.below(100); break;
        case 2: n = 0; break;
        case 3: n = 1 + (int32_t)c.rng.below(8); break;
        case 4: n = 0xFF; break;
        default: n = 1 + (int32_t)c.rng.below(0xFF); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(n); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005b30b0(n, c.rng.u32()); });
    }
}
