// Differential test: ZWINOBJSPRITEHOLDER_vf023 (0x005AE370) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf023.cpp"

LAB_TEST(0x005AE370, 58, ZWINOBJSPRITEHOLDER_vf023) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AE370;
    enum { kN = 5 };
    alignas(16) uint8_t self[0x30], state[8], pool[kN][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(state, sizeof state);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, state, sizeof state);
        lab::fill(c.rng, pool, sizeof pool);
        for (int n = 0; n < kN; ++n)                                // first dword of a block = next block (or null)
            lab::put32(pool[n], 0x0, (n + 1 < kN && c.rng.below(3) != 0) ? (uint32_t)(uintptr_t)pool[n + 1] : 0u);
        lab::put32(self, 0x10, c.rng.below(8));                     // reset value
        lab::put32(self, 0x18, c.rng.below(4));                     // step
        lab::put32(state, 0x0, c.rng.below(6) == 0 ? 0u : (uint32_t)(uintptr_t)pool[c.rng.below(kN)]);
        lab::put32(state, 0x4, (uint32_t)((int32_t)c.rng.below(10) - 4));      // -4 .. 5: crosses zero
        if (c.rng.below(10) == 0) lab::put32(state, 0x4, c.rng.coin() ? 0x80000000u : 0x7FFFFFFFu);   // sign-bit vs overflow (SF is what counts)
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, state); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf023(self, nullptr, state);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
