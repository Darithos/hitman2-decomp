// Differential test: ZROOM_vf216 (0x0044F110) against the original code.
#include "lab.h"
#include "chain.h"
#include "../../src/engine/ZROOM_vf216.cpp"

LAB_TEST(0x0044F110, 179, ZROOM_vf216) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0044F110;
    alignas(16) uint8_t self[0xC0], outb[0x240];
    lab::RangeChain ch;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ch.node, sizeof ch.node);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        lab::put32(self, 0xAB, ch.build(c.rng));
        uint8_t* out = outb + 0x10 * c.rng.below(2);
        uint8_t* limit = out + 4 * c.rng.below(60) - (c.rng.below(10) == 0 ? 8 : 0);      // sometimes already at / below the output pointer
        if (c.rng.below(8) == 0) out = ch.node[0] + 0x10;                    // output overwriting the head node's own entries
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, out, limit); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZROOM_vf216(self, nullptr, out, limit);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
