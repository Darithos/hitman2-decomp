// Differential test: ZBOXGATEGROUP_vf170 (0x0042F6F0) against the original code.
#include "lab.h"
#include "../../src/engine/ZBOXGATEGROUP_vf170.cpp"

LAB_TEST(0x0042F6F0, 121, ZBOXGATEGROUP_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0042F6F0;
    alignas(16) uint8_t self[0x80], pt[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pt, sizeof pt);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pt, sizeof pt);
        const uint32_t mode = c.rng.below(3);
        for (int k = 0; k < 3; ++k) {
            if (mode == 0) {                                         // small integers: ties with the bounds are common
                lab::putF(pt, 4 * k, (float)((int)c.rng.below(7) - 3));
                lab::putF(self, 0x5C + 4 * k, (float)((int)c.rng.below(7) - 3));
                lab::putF(self, 0x68 + 4 * k, (float)((int)c.rng.below(7) - 3));
            } else if (mode == 1) {
                lab::putF(pt, 4 * k, c.rng.f(-10.0f, 10.0f));
                lab::putF(self, 0x5C + 4 * k, c.rng.f(-10.0f, 10.0f));
                lab::putF(self, 0x68 + 4 * k, c.rng.f(-10.0f, 10.0f));
            } else {                                                 // NaN / Inf / zeros anywhere
                lab::put32(pt, 4 * k, lab::specialF32(c.rng));
                if (c.rng.below(3) == 0) lab::put32(self, 0x5C + 4 * k, lab::specialF32(c.rng)); else lab::putF(self, 0x5C + 4 * k, (float)((int)c.rng.below(3) - 2));
                if (c.rng.below(3) == 0) lab::put32(self, 0x68 + 4 * k, lab::specialF32(c.rng)); else lab::putF(self, 0x68 + 4 * k, (float)((int)c.rng.below(3)));
            }
        }
        lab::Both(c, sc, 0, [&] { return original(self, pt); }, [&] { return h2::impl::ZBOXGATEGROUP_vf170(self, nullptr, pt); });
    }
}
