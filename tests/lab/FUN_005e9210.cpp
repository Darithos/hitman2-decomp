// Differential test: FUN_005e9210 (0x005E9210, __thiscall(key), RET 4) against the original code. A chain of up to 3 table descriptors (0x110 bytes each, next pointer at +0x98, first index at
// +0x104, count at +0x108, record array pointer at +0x10C); the function returns the address of the 0x1C-byte record `key - first` of the first descriptor covering the key, or 0. No calls, no
// globals. Keys sit at the boundaries (first-1, first, first+count-1, first+count), counts are 0 sometimes (skipped descriptor) and first+count can wrap around 2^32.
#include "lab.h"
#include "../../src/engine/FUN_005e9210.cpp"

LAB_TEST(0x005E9210, 70, FUN_005e9210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E9210;
    alignas(16) uint8_t d[3][0x110];
    lab::Scene sc;
    for (int k = 0; k < 3; ++k) sc.add(d[k], sizeof d[k]);
    for (int i = 0; i < 6000; ++i) {
        const uint32_t len = 1 + c.rng.below(3);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::fill(c.rng, d[k], sizeof d[k]);
            const uint32_t m = c.rng.below(6);
            const uint32_t first = (m == 0) ? 0xFFFFFFF0u + c.rng.below(16) : c.rng.below(100);        // m == 0: the range wraps
            const uint32_t count = (c.rng.below(4) == 0) ? 0u : (m == 1) ? 0xFFFFFFFFu : c.rng.below(60);
            lab::put32(d[k], 0x104, first);
            lab::put32(d[k], 0x108, count);
            lab::put32(d[k], 0x10C, c.rng.u32());
            if (k + 1 < len) lab::putp(d[k], 0x98, d[k + 1]); else lab::put32(d[k], 0x98, 0);
        }
        const uint32_t k = c.rng.below(len);
        const uint32_t first = lab::get32(d[k], 0x104), count = lab::get32(d[k], 0x108);
        uint32_t key;
        switch (c.rng.below(8)) {
            case 0: key = first; break;
            case 1: key = first - 1; break;
            case 2: key = first + count - 1; break;
            case 3: key = first + count; break;
            case 4: key = first + c.rng.below(count < 0xFFFFFFFFu ? count + 1 : 1000u); break;
            case 5: key = c.rng.below(200); break;
            case 6: key = 0xFFFFFFFFu; break;
            default: key = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(d[0], key); }, [&] { return h2::impl::FUN_005e9210(d[0], nullptr, key); });
    }
}
