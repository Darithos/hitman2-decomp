// Differential test: ZGEOM_vf115 (0x0043E880) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf115.cpp"

LAB_TEST(0x0043E880, 38, ZGEOM_vf115) {
    typedef bool(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043E880;
    alignas(16) uint8_t obj[0x30], cls[6][0x40];
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t depth = c.rng.below(7);                                  // 0 = no class at all
        uint32_t ids[6];
        for (uint32_t k = 0; k < 6; ++k) {
            lab::fill(c.rng, cls[k], sizeof cls[k]);
            ids[k] = c.rng.u32();
            lab::put32(cls[k], 0x23, ids[k]);
            if (k + 1 < depth) lab::putp(cls[k], 0x0C, cls[k + 1]); else lab::put32(cls[k], 0x0C, 0);
        }
        if (depth) lab::putp(obj, 0x0C, cls[0]); else lab::put32(obj, 0x0C, 0);
        uint32_t key = c.rng.u32();
        if (depth && c.rng.below(3) != 0) key = ids[c.rng.below(depth)];        // an id somewhere in the chain
        else if (c.rng.below(6) == 0) key = ids[5];                              // an id of a class that is not linked
        const bool o = lab::Orig(c, [&] { return original(obj, key); });
        const bool m = h2::impl::ZGEOM_vf115(obj, nullptr, key);
        c.eq32(o, m, "return");
    }
}
