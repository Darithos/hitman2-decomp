// Differential test: ZWINOBJSPRITEHOLDER_vf060 (0x005AF2B0) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf060.cpp"

LAB_TEST(0x005AF2B0, 33, ZWINOBJSPRITEHOLDER_vf060) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005AF2B0;
    alignas(16) uint8_t self[0x20], table[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        for (int k = 0; k < 0x100; k += 4)
            if (c.rng.below(3) == 0) lab::put32(table, k, 0);       // null entries are common
        const uint32_t index = c.rng.below(14) - (c.rng.below(5) == 0 ? 3 : 0);   // includes indices that wrap below 0 (32-bit)
        lab::put32(self, 0x18, index);
        const uint8_t* arg = table + 0x40;                          // the table pointer sits mid-block so index - 2 may be negative
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, arg); });
        sc.keepOrig();
        const uint32_t m = h2::impl::ZWINOBJSPRITEHOLDER_vf060(self, nullptr, arg);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
