// Differential test: ZTreeGroup_vf175 (0x00455DD0) against the original code.
#include "lab.h"
#include "../../src/engine/ZTreeGroup_vf175.cpp"

LAB_TEST(0x00455DD0, 40, ZTreeGroup_vf175) {
    typedef uint16_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00455DD0;
    alignas(16) uint8_t obj[0xA0], block[0x420], cell[8];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(block, sizeof block);
    sc.add(cell, sizeof cell);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, block, sizeof block);
        lab::fill(c.rng, cell, sizeof cell);
        if (c.rng.below(5) == 0) lab::put32(obj, 0x7B, 0); else lab::putp(obj, 0x7B, block);
        void* out = cell;
        switch (c.rng.below(8)) {
            case 0: out = obj + 0x7B; break;                      // *out = 0 wipes the block pointer first
            case 1: out = block + 0x2; break;           // *out overwrites the word that is returned
            default: break;
        }
        sc.save();
        const uint16_t o = lab::Orig(c, [&] { return original(obj, out); });
        sc.keepOrig();
        const uint16_t m = h2::impl::ZTreeGroup_vf175(obj, nullptr, out);
        c.eq32(o, m, "return (AX)");
        sc.compare(c, "post-state");
    }
}
