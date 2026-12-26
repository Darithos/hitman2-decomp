// Differential test: ZWINOBJSPRITEHOLDER_vf021 (0x005AE2F0) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf021.cpp"

LAB_TEST(0x005AE2F0, 87, ZWINOBJSPRITEHOLDER_vf021) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AE2F0;
    enum { kN = 5 };
    alignas(16) uint8_t self[0x30], container[0x20], cursor[8], pool[kN][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(container, sizeof container);
    sc.add(cursor, sizeof cursor);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, container, sizeof container);
        lab::fill(c.rng, cursor, sizeof cursor);
        lab::fill(c.rng, pool, sizeof pool);
        for (int n = 0; n < kN; ++n)                                // next-block pointers: forward or null
            lab::put32(pool[n], 0x4, (n + 1 < kN && c.rng.below(3) != 0) ? (uint32_t)(uintptr_t)pool[n + 1] : 0u);
        lab::putp(self, 0x8, container);
        const uint32_t switchAt = c.rng.below(5), endIdx = c.rng.below(5);
        lab::put32(self, 0x10, switchAt);
        lab::put32(self, 0x18, c.rng.below(4));                     // step, may be 0
        lab::put32(container, 0x8, endIdx);
        const uint32_t idx = c.rng.below(6);
        lab::put32(cursor, 0x4, idx);
        // a null block is only legal when the first step does not dereference it (idx != switchAt)
        lab::put32(cursor, 0x0, (idx != switchAt && c.rng.below(5) == 0) ? 0u : (uint32_t)(uintptr_t)pool[c.rng.below(kN)]);
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, cursor); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf021(self, nullptr, cursor);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
