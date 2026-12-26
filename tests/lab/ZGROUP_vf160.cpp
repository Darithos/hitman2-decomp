// Differential test: ZGROUP_vf160 (0x004415B0) against the original code.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf160.cpp"

LAB_TEST(0x004415B0, 133, ZGROUP_vf160) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);          // EAX: marker value / Y / flags(N) / 0, see the reimplementation
    const Fn original = (Fn)0x004415B0;
    enum { kPool = 6 };
    alignas(16) uint8_t self[0x60], cell[8], pool[kPool][0x100], wb[kPool][0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cell, sizeof cell);
    sc.add(pool, sizeof pool);
    sc.add(wb, sizeof wb);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cell, sizeof cell);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, wb, sizeof wb);
        for (int p = 0; p < kPool; ++p) {
            // +0x50 (next sibling) and +0x60 (child) only point to higher-numbered objects (or 0): the walk always terminates
            lab::put32(pool[p], 0x50, (p + 1 < kPool && c.rng.below(5) != 0) ? (uint32_t)(uintptr_t)pool[p + 1 + c.rng.below(kPool - 1 - p)] : 0u);
            lab::put32(pool[p], 0x60, (p + 1 < kPool && c.rng.below(2) != 0) ? (uint32_t)(uintptr_t)pool[p + 1 + c.rng.below(kPool - 1 - p)] : 0u);
            lab::put32(pool[p], 0x54, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)pool[c.rng.below(kPool)]);   // 0 -> flags() constant 0x200002
            lab::putp(pool[p], 0x0C, wb[p]);
            const uint32_t flags = c.rng.u32();
            lab::put32(wb[p], 0x23, c.rng.coin() ? (flags | 0x100000) : (flags & ~0x100000u));
        }
        const int start = (int)c.rng.below(kPool);
        lab::putp(pool[start], 0x54, pool[c.rng.below(kPool)]);                            // the first object's +0x54 is dereferenced unchecked
        lab::putp(cell, 0, pool[start]);
        switch (c.rng.below(5)) {                                                           // this->+0x08 : the stop marker
            case 0: lab::putp(self, 0x08, pool[start]); break;                              // equals the starting object
            case 1: lab::putp(self, 0x08, pool[c.rng.below(kPool)]); break;
            case 2: lab::put32(self, 0x08, 0); break;
            default: break;
        }
        if (c.rng.below(3) == 0) lab::put32(self, 0x4C, 0);
        sc.save();
        const uint32_t eo = lab::Orig(c, [&] { return original(self, cell); });
        sc.keepOrig();
        const uint32_t em = h2::impl::ZGROUP_vf160(self, nullptr, cell);       // pointers are into the test's own blocks, so EAX is compared by value
        c.eq32(eo, em, "EAX");
        sc.compare(c, "post-state");
    }
}
