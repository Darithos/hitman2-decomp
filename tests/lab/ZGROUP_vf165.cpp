// Differential test: ZGROUP_vf165 (0x004416D0) against the original code.
#include "lab.h"
#include "chain.h"
#include "../../src/engine/ZGROUP_vf165.cpp"

LAB_TEST(0x004416D0, 185, ZGROUP_vf165) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004416D0;
    alignas(16) uint8_t self[0x60], outb[0x240];
    lab::RangeChain ch;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ch.node, sizeof ch.node);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        lab::put32(self, 0x48, ch.build(c.rng));
        for (int n = 0; n < ch.used; ++n)
            for (int k = 0; k < ch.pairs[n]; ++k) {
                uint8_t* e = ch.entry(n, k);
                if (c.rng.below(5) != 0) lab::put32(e, 4, (c.rng.u32() & ~7u) | 2);     // kind 2: collected
                if (c.rng.below(4) == 0) lab::put32(e, 4, (c.rng.u32() & ~7u) | (c.rng.below(8) == 2 ? 3 : c.rng.below(8)));
            }
        uint8_t* out = outb + 0x10 * c.rng.below(2);
        uint8_t* limit = out + 4 * c.rng.below(60) - (c.rng.below(10) == 0 ? 8 : 0);      // sometimes already at / below the output pointer
        if (c.rng.below(8) == 0) out = ch.node[0] + 0x10;                    // output overwriting the head node's own entries
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, out, limit); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZGROUP_vf165(self, nullptr, out, limit);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
