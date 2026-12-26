// Differential test: FUN_0050d140 (0x0050D140) against the original code. __fastcall(ECX = first, EDX = last) plus TWO stack arguments (RET 8; the second is never read): copies the dwords of
// [first, last) to dst one by one (read then write per element, skipping the store while the destination pointer is exactly 0), EAX = the destination end. The ranges live in one block so
// that source and destination overlap at random offsets (the per-element order is visible), including the empty range (EAX = dst) and a null destination for a one-element range.
#include "lab.h"
#include "../../src/engine/FUN_0050d140.cpp"

LAB_TEST(0x0050D140, 38, FUN_0050d140) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050D140;
    alignas(16) uint8_t blk[0x100];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    const uint32_t base = (uint32_t)(uintptr_t)blk;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t n = (c.rng.below(5) == 0) ? 0u : c.rng.below(12) + 1u;
        uint32_t so = c.rng.below(0x40), dof = c.rng.below(0x40);
        switch (c.rng.below(6)) {
            case 0: dof = so; break;
            case 1: dof = so + 4; break;
            case 2: so = dof + 4; break;
            case 3: dof = so + 1; break;                       // unaligned, overlapping
            default: break;
        }
        const uint32_t first = base + so, last = first + 4u * n;
        uint32_t dst = base + dof;
        if (n == 1 && c.rng.below(4) == 0) dst = 0u;           // a null destination is only safe for a single element (the pointer advances to 4)
        const uint32_t extra = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(first, last, dst, extra); }, [&] { return h2::impl::FUN_0050d140(first, last, dst, extra); });
    }
}
