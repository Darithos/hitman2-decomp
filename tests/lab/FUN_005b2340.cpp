// Differential test: FUN_005b2340 (0x005B2340) against the original code. A true register convention: CL and DL are the inputs (the upper bytes of ECX/EDX are random junk, as in the
// callers), EAX is 0 or 1 in full. Boundary bytes around 'A'/'Z' and the signed-byte edge (0x7F/0x80/0xFF) are driven, with pairs that differ only by case.
#include "lab.h"
#include "../../src/engine/FUN_005b2340.cpp"

LAB_TEST(0x005B2340, 34, FUN_005b2340) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x005B2340;
    lab::Scene sc;
    static const uint8_t kB[] = {0x00, 0x20, 0x40, 0x41, 0x42, 0x59, 0x5A, 0x5B, 0x60, 0x61, 0x62, 0x7A, 0x7B, 0x7F, 0x80, 0xC1, 0xDA, 0xFF};
    for (int i = 0; i < 6000; ++i) {
        uint8_t x = (c.rng.below(4) == 0) ? (uint8_t)c.rng.u32() : kB[c.rng.below(sizeof kB)];
        uint8_t y;
        switch (c.rng.below(4)) {
        case 0: y = x; break;
        case 1: y = (uint8_t)(x ^ 0x20); break;
        case 2: y = (uint8_t)(x + 0x20); break;
        default: y = kB[c.rng.below(sizeof kB)]; break;
        }
        const uint32_t a = (c.rng.u32() & 0xFFFFFF00u) | x, b = (c.rng.u32() & 0xFFFFFF00u) | y;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_005b2340(a, b); });
    }
}
