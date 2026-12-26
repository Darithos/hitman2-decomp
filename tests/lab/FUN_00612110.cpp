// Differential test: FUN_00612110 (0x00612110) against the original code: __stdcall (a1 = table, a2 = value, RET 8), no calls, no globals. The table header dword is the record
// count (0..5, incl. 0 and the "found at the first / middle / last record" and "not found" cases); records are 0x48 bytes, the compared dword is their first one.
#include "lab.h"
#include "../../src/engine/FUN_00612110.cpp"

LAB_TEST(0x00612110, 42, FUN_00612110) {
    typedef uint32_t(__stdcall * Fn)(const void*, uint32_t);
    const Fn original = (Fn)0x00612110;
    alignas(16) uint8_t tab[0x48 * 7];
    lab::Scene sc;
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t n = c.rng.below(6);
        lab::put32(tab, 0, n);
        for (uint32_t k = 1; k <= 6; ++k) lab::put32(tab, 0x48 * k, c.rng.below(4));          // few distinct values: duplicates and matches are common
        uint32_t a2 = c.rng.below(5) == 0 ? c.rng.u32() : c.rng.below(5);
        if (n > 0 && c.rng.below(3) == 0) a2 = lab::get32(tab, 0x48 * (1 + c.rng.below(n)));    // a value that is in the table
        lab::Both(c, sc, c.rng.u32(), [&] { return original(tab, a2); }, [&] { return h2::impl::FUN_00612110(nullptr, nullptr, tab, a2); });
    }
}
