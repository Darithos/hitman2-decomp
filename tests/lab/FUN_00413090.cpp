// Differential test: FUN_00413090 (0x00413090) against the original (__thiscall, one stack argument, RET 4, float left in ST0). The id is driven over 0x10000..0x10006 (both sides of the 0x10002 compare, the -3 path), 0, 0xFFFFFFFF and random values.
// The returned ST0 is stored as a float and its BITS are compared (NaN payloads, signed zeros, denormals; a signalling NaN comes out quieted by FLD on both sides).
#include "lab.h"
#include "../../src/engine/FUN_00413090.cpp"

LAB_TEST(0x00413090, 61, FUN_00413090) {
    typedef float(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00413090;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (unsigned off = 0x42; off < 0xA0; off += 4) lab::put32(self, off, lab::specialF32(c.rng));
        static const uint32_t ids[] = {0x10000u, 0x10001u, 0x10002u, 0x10003u, 0x10004u, 0x10005u, 0x10006u, 0u, 1u, 0xFFFFFFFFu, 0x10000u, 0x10001u, 0x10003u, 0x10004u};
        const uint32_t a = ids[c.rng.below(sizeof ids / sizeof ids[0])];
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float f = original(self, a); uint32_t u; memcpy(&u, &f, 4); return u; },
                  [&] { const float f = h2::impl::FUN_00413090(self, nullptr, a); uint32_t u; memcpy(&u, &f, 4); return u; });
    }
}
