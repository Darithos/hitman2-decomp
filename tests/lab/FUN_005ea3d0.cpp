// Differential test: FUN_005ea3d0 (0x005EA3D0, __stdcall(dst, src, n), RET 0xC; ECX/EDX are not inputs) against the original code, called through lab::EaxThunk (the caller's EAX on entry is a
// random K, passed as `entryEax` to the reimplementation): n == 0 returns K untouched; otherwise EAX is the running pointer (src + 2 + 4 * rounds). One 160-byte block holds both buffers, so
// dst and src overlap in many cases (the byte order of the copy matters then); n runs 0..40 and is rounded UP to a multiple of 4 by the function (the block has room for the overrun).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ea3d0.cpp"

LAB_TEST(0x005EA3D0, 80, FUN_005ea3d0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005EA3D0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t blk[160];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t base = (uint32_t)(uintptr_t)blk;
        const uint32_t da = c.rng.below(60), sa = (c.rng.below(3) == 0) ? da + c.rng.below(8) : c.rng.below(60);
        uint32_t n;
        switch (c.rng.below(5)) {
            case 0: n = 0; break;
            case 1: n = 1 + c.rng.below(4); break;          // 1..4: one round
            case 2: n = 4 * (1 + c.rng.below(8)); break;    // exact multiples
            default: n = c.rng.below(41); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(base + da, base + sa, n); },
                  [&] { return h2::impl::FUN_005ea3d0(nullptr, k, base + da, base + sa, n); });
    }
}
