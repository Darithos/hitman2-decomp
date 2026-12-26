// Differential test: FUN_005dda70 (0x005DDA70) against the original code: min of two UNSIGNED dwords returned by address, true register convention (ECX = &a, EDX = &b, no stack argument,
// plain RET). Both pointers point into one scene block (so the returned address is the same for the original and for ours and is compared in full); the values are driven through ties,
// +-1 neighbours and the sign boundary, and the aliasing case a == b.
#include "lab.h"
#include "../../src/engine/FUN_005dda70.cpp"

LAB_TEST(0x005DDA70, 11, FUN_005dda70) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DDA70;
    alignas(16) uint32_t cells[4];
    lab::Scene sc;
    sc.add(cells, sizeof cells);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, cells, sizeof cells);
        const uint32_t k = c.rng.below(8);
        const uint32_t base = (k < 3) ? c.rng.u32() : (k == 3 ? 0x7FFFFFFFu : (k == 4 ? 0x80000000u : (k == 5 ? 0u : (k == 6 ? 0xFFFFFFFFu : 1u))));
        const uint32_t d = c.rng.below(5);
        cells[0] = base;
        cells[1] = (d == 0) ? base : (d == 1) ? base + 1u : (d == 2) ? base - 1u : (d == 3) ? ~base : c.rng.u32();
        void* a = &cells[0];
        void* b = (c.rng.below(10) == 0) ? (void*)&cells[0] : (void*)&cells[1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_005dda70((const uint32_t*)a, (const uint32_t*)b); });
    }
}
