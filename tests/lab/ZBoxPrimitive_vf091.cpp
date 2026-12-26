// Differential test: ZBoxPrimitive_vf091 (0x0044BCF0) against the original code.
#include "lab.h"
#include "../../src/engine/ZBoxPrimitive_vf091.cpp"

LAB_TEST(0x0044BCF0, 117, ZBoxPrimitive_vf091) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x0044BCF0;
    alignas(16) uint8_t self[0x30], pt[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pt, sizeof pt);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pt, sizeof pt);
        uint32_t rBits;
        const uint32_t mode = c.rng.below(3);
        if (mode == 0) {                                           // small integers: |p| == half - radius ties are common
            for (int k = 0; k < 3; ++k) {
                lab::putF(self, 0x18 + 4 * k, (float)((int)c.rng.below(8)));
                lab::putF(pt, 4 * k, (float)((int)c.rng.below(9) - 4));
            }
            const float r = (float)((int)c.rng.below(4));
            memcpy(&rBits, &r, 4);
        } else if (mode == 1) {
            for (int k = 0; k < 3; ++k) {
                lab::putF(self, 0x18 + 4 * k, c.rng.f(0.0f, 10.0f));
                lab::putF(pt, 4 * k, c.rng.f(-10.0f, 10.0f));
            }
            const float r = c.rng.f(0.0f, 3.0f);
            memcpy(&rBits, &r, 4);
        } else {                                                   // NaN / Inf / zeros anywhere
            for (int k = 0; k < 3; ++k) {
                if (c.rng.below(3) == 0) lab::put32(self, 0x18 + 4 * k, lab::specialF32q(c.rng)); else lab::putF(self, 0x18 + 4 * k, c.rng.f(0.0f, 5.0f));
                if (c.rng.below(3) == 0) lab::put32(pt, 4 * k, lab::specialF32(c.rng)); else lab::putF(pt, 4 * k, c.rng.f(-3.0f, 3.0f));
            }
            rBits = (c.rng.below(3) == 0) ? lab::specialF32q(c.rng) : 0x3F800000u;
        }
        for (int k = 0; k < 3; ++k) lab::quietF32(self, 0x18 + 4 * k);
        lab::Both(c, sc, 0, [&] { return original(self, pt, rBits); }, [&] { return (uint32_t)h2::impl::ZBoxPrimitive_vf091(self, nullptr, pt, rBits); }, 0xFF);
    }
}
