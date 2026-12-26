// Differential test: FUN_005fa370 (0x005FA370) against the original code: __thiscall, no stack argument; resets flags, optionally detaches the child at [this+0x21] (state [this+0x61] == 3) and zeroes
// 0x100A dwords at this+0x6B with `rep stosd`. The 16 KiB body is random once and only its header is re-randomised per case (the big region stays compared in the post-state). EAX = 0.
#include "lab.h"
#include "../../src/engine/FUN_005fa370.cpp"

LAB_TEST(0x005FA370, 79, FUN_005fa370) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA370;
    alignas(16) static uint8_t self[0x4100];
    alignas(16) static uint8_t child[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    lab::fill(c.rng, self, sizeof self);
    for (int i = 0; i < 2000; ++i) {
        lab::fill(c.rng, self, 0x90);
        if ((i & 63) == 0) lab::fill(c.rng, self + 0x90, sizeof self - 0x90);
        lab::fill(c.rng, child, sizeof child);
        const uint32_t st = (c.rng.below(3) == 0) ? c.rng.u32() : (c.rng.below(2) ? 3u : c.rng.below(5));
        lab::put32(self, 0x61, st);
        if (c.rng.below(3) != 0) lab::putp(self, 0x21, child); else lab::put32(self, 0x21, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa370(self, nullptr); });
    }
}
