// Differential test: ZROOM_vf211 (0x0044E7D0) against the original code.
#include "lab.h"
#include "chain.h"
#include "../../src/engine/ZROOM_vf211.cpp"

LAB_TEST(0x0044E7D0, 181, ZROOM_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0044E7D0;
    alignas(16) uint8_t self[0xC0], outb[0x400], objs[8][0x70];
    lab::RangeChain ch;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ch.node, sizeof ch.node);
    sc.add(outb, sizeof outb);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        lab::fill(c.rng, objs, sizeof objs);
        lab::put32(self, 0xAF, ch.build(c.rng));
        for (int n = 0; n < ch.used; ++n)
            for (int k = 0; k < ch.pairs[n]; ++k) {
                uint8_t* e = ch.entry(n, k);
                const uint32_t a = c.rng.below(8), b = (c.rng.below(5) == 0) ? c.rng.below(8) : a + c.rng.below(8 - a);   // mostly lo <= hi
                lab::put32(e, 0, (uint32_t)(uintptr_t)objs[a] + c.rng.below(8));                  // low bits are flags and get masked
                lab::put32(e, 4, (uint32_t)(uintptr_t)objs[b] + c.rng.below(0x70) );             // hi anywhere inside the object: last start <= hi
            }
        uint8_t* out = outb + 0x10 * c.rng.below(2);
        uint8_t* limit = out + 4 * c.rng.below(0x80) - (c.rng.below(10) == 0 ? 8 : 0);
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, out, limit); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZROOM_vf211(self, nullptr, out, limit);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
