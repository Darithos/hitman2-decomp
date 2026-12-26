// Differential test: ZGEOM_vf092 (0x0043D050) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf092.cpp"

LAB_TEST(0x0043D050, 108, ZGEOM_vf092) {
    typedef bool(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0043D050;
    alignas(16) uint8_t obj[0x30], box[0x60], v[16];
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, box, sizeof box);
        lab::putp(obj, 0x08, box);
        for (uint32_t k = 0; k < 3; ++k) {
            const float lim = c.rng.f(0.0f, 100.0f);
            if (c.rng.below(10) == 0) lab::put32(box, 0x40 + 4 * k, lab::specialF32(c.rng)); else lab::putF(box, 0x40 + 4 * k, lim);
            const float mag = c.rng.coin() ? lim : c.rng.f(0.0f, 120.0f);          // exactly on the limit half of the time
            float x = c.rng.below(3) == 0 ? mag * 1.0000001f : mag;
            x = c.rng.coin() ? -x : x;
            if (c.rng.below(10) == 0) lab::put32(v, 4 * k, lab::specialF32(c.rng)); else lab::putF(v, 4 * k, x);
        }
        // mostly in range on the first components so that the later ones are reached
        if (c.rng.below(3) != 0) { for (uint32_t k = 0; k < 2; ++k) lab::putF(v, 4 * k, c.rng.f(-1.0f, 1.0f) * 0.001f); lab::putF(box, 0x40, 1.0f); lab::putF(box, 0x44, 1.0f); }
        const bool o = lab::Orig(c, [&] { return original(obj, v); });
        const bool m = h2::impl::ZGEOM_vf092(obj, nullptr, v);
        c.eq32(o, m, "return");
    }
}
