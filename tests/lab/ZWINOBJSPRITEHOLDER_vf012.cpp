// Differential test: ZWINOBJSPRITEHOLDER_vf012 (0x005AE180) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf012.cpp"

LAB_TEST(0x005AE180, 55, ZWINOBJSPRITEHOLDER_vf012) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005AE180;
    enum { kChunks = 8, kSize = 0x200, kBase = 0x80 };            // each chunk sits at +0x80 so negative indices stay inside the mock
    alignas(16) uint8_t self[0x30], pool[kChunks][kSize];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        for (int k = 0; k < kChunks; ++k)                          // chunk k links to k+1; the last links to itself (an overshoot stays in memory)
            lab::putp(pool[k] + kBase, 0x04, pool[k + 1 < kChunks ? k + 1 : k] + kBase);
        lab::putp(self, 0x04, pool[0] + kBase);
        const int32_t perChunk = 1 + (int32_t)c.rng.below(6);
        lab::put32(self, 0x0C, (uint32_t)perChunk | (c.rng.coin() ? 0x80000000u : 0u));     // bit 31 is masked off
        const int32_t count = (int32_t)c.rng.below(43) - 2;       // -2 .. 40
        lab::put32(self, 0x14, (uint32_t)count);
        lab::put32(self, 0x18, (uint32_t)((int32_t)c.rng.below(9) - 4));                   // element size -4 .. 4 dwords
        int32_t index = (int32_t)c.rng.below((uint32_t)(count + 8)) - 3;                    // below, at and above the count; also negative
        if (c.rng.below(8) == 0) index = count;                    // exactly at the count: out of range
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, index); });
        sc.keepOrig();
        const uint32_t m = h2::impl::ZWINOBJSPRITEHOLDER_vf012(self, nullptr, index);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
