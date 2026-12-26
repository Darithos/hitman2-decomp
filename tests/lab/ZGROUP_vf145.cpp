// Differential test: ZGROUP_vf145 (0x004405F0) against the original code.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf145.cpp"

LAB_TEST(0x004405F0, 25, ZGROUP_vf145) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004405F0;
    alignas(16) uint8_t obj[0x30], node[12][0x60];
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t len = c.rng.below(13);
        for (uint32_t k = 0; k < 12; ++k) {
            lab::fill(c.rng, node[k], sizeof node[k]);
            if (k + 1 < len) lab::putp(node[k], 0x50, node[k + 1]); else lab::put32(node[k], 0x50, 0);
        }
        if (len) lab::putp(obj, 0x08, node[0]); else lab::put32(obj, 0x08, 0);
        const uint32_t o = lab::Orig(c, [&] { return original(obj); });
        const uint32_t m = h2::impl::ZGROUP_vf145(obj, nullptr);
        c.eq32(o, m, "return (chain length)");
    }
}
