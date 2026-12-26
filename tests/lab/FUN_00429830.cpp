// Differential test: FUN_00429830 (0x00429830, true register convention: ECX = out, EDX = first run; stack: n1, second run, n2; RET 0xC) against the original code.
// Runs of 0..8 unsigned dwords (sorted, with ties and equal values, and unsorted garbage runs) are merged into an output block. No calls, no globals. EAX = end of the second run.
#include "lab.h"
#include "../../src/engine/FUN_00429830.cpp"

LAB_TEST(0x00429830, 155, FUN_00429830) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, void*, uint32_t);
    const Fn original = (Fn)0x00429830;
    alignas(16) uint32_t ra[16];
    alignas(16) uint32_t rb[16];
    alignas(16) uint32_t outBlk[40];
    lab::Scene sc;
    sc.add(ra, sizeof ra);
    sc.add(rb, sizeof rb);
    sc.add(outBlk, sizeof outBlk);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, ra, sizeof ra);
        lab::fill(c.rng, rb, sizeof rb);
        lab::fill(c.rng, outBlk, sizeof outBlk);
        const uint32_t n1 = c.rng.below(9), n2 = c.rng.below(9);
        const uint32_t mode = c.rng.below(4);
        for (uint32_t k = 0; k < 16; ++k) {
            ra[k] = mode == 0 ? c.rng.u32() : c.rng.below(6) * (mode == 3 ? 0x40000000u : 1u);   // small values: ties; mode 3: values with the top bit (unsigned compare)
            rb[k] = mode == 0 ? c.rng.u32() : c.rng.below(6) * (mode == 3 ? 0x40000000u : 1u);
        }
        if (mode != 0) {                                                                         // sort (ties stay)
            for (uint32_t x = 0; x < 15; ++x) for (uint32_t y = 0; y + 1 < 16 - x; ++y) { if (ra[y] > ra[y + 1]) { uint32_t t = ra[y]; ra[y] = ra[y + 1]; ra[y + 1] = t; } if (rb[y] > rb[y + 1]) { uint32_t t = rb[y]; rb[y] = rb[y + 1]; rb[y + 1] = t; } }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(outBlk, ra, n1, rb, n2); }, [&] { return h2::impl::FUN_00429830((uint32_t)(uintptr_t)outBlk, (uint32_t)(uintptr_t)ra, n1, (uint32_t)(uintptr_t)rb, n2); });
    }
}
