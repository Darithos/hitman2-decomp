// Differential test: FUN_004130d0 (0x004130D0) against the original (__thiscall, one stack argument, RET 4, float left in ST0). The index is driven over 0..0x12 (both sides of the 0x10 compare), 0xFFFFFFFF and random values (the constant 0x0063B7F0 is returned above 0x10).
// The returned ST0 is stored as a float and its BITS are compared (NaN payloads, signed zeros, denormals; a signalling NaN comes out quieted by FLD on both sides).
#include "lab.h"
#include "../../src/engine/FUN_004130d0.cpp"

LAB_TEST(0x004130D0, 25, FUN_004130d0) {
    typedef float(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004130D0;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (unsigned off = 0x42; off < 0xA0; off += 4) lab::put32(self, off, lab::specialF32(c.rng));

        const uint32_t a = c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(0x13);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float f = original(self, a); uint32_t u; memcpy(&u, &f, 4); return u; },
                  [&] { const float f = h2::impl::FUN_004130d0(self, nullptr, a); uint32_t u; memcpy(&u, &f, 4); return u; });
    }
}
