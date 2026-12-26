// Differential test: ZGEOM_vf045 (0x0043BAE0) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf045.cpp"

LAB_TEST(0x0043BAE0, 14, ZGEOM_vf045) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043BAE0;
    alignas(16) uint8_t obj[0x30], inner[0x30];
    for (int i = 0; i < 2000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, inner, sizeof inner);
        if (c.rng.below(4) == 0) lab::put32(obj, 0x10, 0); else lab::putp(obj, 0x10, inner);
        const uint32_t o = lab::Orig(c, [&] { return original(obj); });
        const uint32_t m = h2::impl::ZGEOM_vf045(obj, nullptr);
        c.eq32(o, m, "return");
    }
}
