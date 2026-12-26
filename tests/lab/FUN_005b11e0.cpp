// Differential test: FUN_005b11e0 (0x005B11E0, __stdcall (s), RET 4, no ECX use) against the original code: longest-match lookup in the 18-entry table at 0x006997D4 (stride 0x14, entry text
// stored backwards below its length dword). The table 0x006997A0..0x0069993C is declared as a scene global (random each iteration), then rewritten: lengths 0..8 (sometimes random 32-bit),
// and for each entry the first m bytes of the text equal the argument string (m <= len; full matches about half of the time) so that the best-length update (signed compare) and the
// no-match / null-argument returns are all driven.
#include "lab.h"
#include "../../src/engine/FUN_005b11e0.cpp"

LAB_TEST(0x005B11E0, 126, FUN_005b11e0) {
    typedef uint32_t(__stdcall * Fn)(const uint8_t*);
    const Fn original = (Fn)0x005B11E0;
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(arg, sizeof arg);
    sc.global(0x006997A0, 0x19C);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arg, sizeof arg);
        for (int k = 0; k < 12; ++k) arg[k] = (uint8_t)(1u + c.rng.below(4));       // few distinct bytes: partial matches are likely
        sc.randomizeGlobals(c.rng);
        for (uint32_t e = 0; e < 18; ++e) {
            const uint32_t ea = 0x006997D4u + 0x14u * e;
            uint32_t len = c.rng.below(10) == 0 ? c.rng.u32() : c.rng.below(9);
            sc.setG<uint32_t>(ea, len);
            if (len > 8u) continue;
            const uint32_t m = c.rng.coin() ? len : c.rng.below(len + 1);
            for (uint32_t k = 0; k < m; ++k) sc.setG<uint8_t>(ea - 1u - k, arg[k]);
        }
        const uint8_t* a = c.rng.below(12) == 0 ? nullptr : arg;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::FUN_005b11e0(nullptr, nullptr, a); });
    }
}
