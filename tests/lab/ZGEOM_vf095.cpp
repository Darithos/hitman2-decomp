// Differential test: ZGEOM_vf095 (0x0043CF70) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf095.cpp"

LAB_TEST(0x0043CF70, 216, ZGEOM_vf095) {
    typedef float(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0043CF70;
    alignas(16) uint8_t obj[0x20], box[0x60], pt[0x10];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(box, sizeof box);
    sc.add(pt, sizeof pt);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, box, sizeof box);
        lab::fill(c.rng, pt, sizeof pt);
        lab::putp(obj, 0x08, box);
        const uint32_t mode = c.rng.below(4);
        for (int k = 0; k < 3; ++k) {
            switch (mode) {
                case 0:                                              // small integers: exact, many ties between the three axes
                    lab::putF(pt, 4 * k, (float)((int)c.rng.below(9) - 4));
                    lab::putF(box, 0x30 + 4 * k, (float)((int)c.rng.below(9) - 4));
                    lab::putF(box, 0x40 + 4 * k, (float)((int)c.rng.below(5)));
                    break;
                case 1:                                              // general reals
                    lab::putF(pt, 4 * k, c.rng.f(-100.0f, 100.0f));
                    lab::putF(box, 0x30 + 4 * k, c.rng.f(-100.0f, 100.0f));
                    lab::putF(box, 0x40 + 4 * k, c.rng.f(0.0f, 50.0f));
                    break;
                case 2:                                              // NaN / infinities / zeros / denormals in any slot
                    if (c.rng.below(3) == 0) lab::put32(pt, 4 * k, lab::specialF32(c.rng));
                    else lab::putF(pt, 4 * k, c.rng.f(-4.0f, 4.0f));
                    if (c.rng.below(3) == 0) lab::put32(box, 0x30 + 4 * k, lab::specialF32(c.rng));
                    if (c.rng.below(3) == 0) lab::put32(box, 0x40 + 4 * k, lab::specialF32(c.rng));
                    break;
                default:                                             // huge and tiny magnitudes (x87 extended vs float rounding)
                    lab::putF(pt, 4 * k, c.rng.f(-1.0f, 1.0f) * ((c.rng.u32() & 1) ? 1e30f : 1e-30f));
                    lab::putF(box, 0x30 + 4 * k, c.rng.f(-1.0f, 1.0f) * ((c.rng.u32() & 1) ? 1e30f : 1e-30f));
                    lab::putF(box, 0x40 + 4 * k, c.rng.f(0.0f, 1.0f) * ((c.rng.u32() & 1) ? 1e30f : 1e-30f));
                    break;
            }
        }
        sc.save();
        const float o = lab::Orig(c, [&] { return original(obj, pt); });
        sc.keepOrig();
        const float m = h2::impl::ZGEOM_vf095(obj, nullptr, pt);
        c.eqF(o, m, "return");
        sc.compare(c, "post-state");
    }
}
