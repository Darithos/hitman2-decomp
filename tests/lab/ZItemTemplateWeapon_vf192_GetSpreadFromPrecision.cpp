// Differential test: ZItemTemplateWeapon_vf192_GetSpreadFromPrecision (0x00475690) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf192_GetSpreadFromPrecision.cpp"

LAB_TEST(0x00475690, 68, ZItemTemplateWeapon_vf192_GetSpreadFromPrecision) {
    typedef float(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00475690;
    alignas(16) uint8_t obj[0xE0];
    static const float edge[] = {1.0f, 0.0f, 11.0f, 10.999f, 11.001f, 0.999f, 1.001f, -1.0f, 100.0f, 2.5f, 1e30f, -1e30f};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        switch (c.rng.below(3)) {
            case 0: lab::putF(obj, 0xC8, c.rng.f(-5.0f, 20.0f)); break;
            case 1: lab::putF(obj, 0xC8, edge[c.rng.below(12)]); break;
            default: lab::put32(obj, 0xC8, lab::specialF32(c.rng)); break;
        }
        const float o = lab::Orig(c, [&] { return original(obj); });
        const float m = h2::impl::ZItemTemplateWeapon_vf192_GetSpreadFromPrecision(obj, nullptr);
        c.eqF(o, m, "return");
    }
}
