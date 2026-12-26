// Differential test: ZItemTemplateWeapon_vf208_ComputeImpactAtDistance (0x00475950) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf208_ComputeImpactAtDistance.cpp"

LAB_TEST(0x00475950, 103, ZItemTemplateWeapon_vf208_ComputeImpactAtDistance) {
    typedef float(__thiscall * Fn)(void*, void*, float);
    const Fn original = (Fn)0x00475950;
    alignas(16) uint8_t obj[0xE0];
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const float nearR = c.rng.f(0.0f, 3000.0f);
        const float farR = c.rng.below(10) == 0 ? nearR - c.rng.f(0.0f, 100.0f) : nearR + c.rng.f(1.0f, 6000.0f);   // sometimes far <= near
        lab::putF(obj, 0xCC, nearR);
        lab::putF(obj, 0xD0, farR);
        lab::putF(obj, 0xD8, c.rng.f(-10.0f, 50.0f));
        float d;
        switch (c.rng.below(7)) {
            case 0: d = nearR; break;
            case 1: d = farR; break;
            case 2: d = nearR - c.rng.f(0.0f, 500.0f); break;
            case 3: d = farR + c.rng.f(0.0f, 500.0f); break;
            case 4: { uint32_t b = lab::specialF32(c.rng); memcpy(&d, &b, 4); break; }
            default: d = c.rng.f(nearR, farR > nearR ? farR : nearR + 1.0f); break;
        }
        const float o = lab::Orig(c, [&] { return original(obj, nullptr, d); });
        const float m = h2::impl::ZItemTemplateWeapon_vf208_ComputeImpactAtDistance(obj, nullptr, nullptr, d);
        c.eqF(o, m, "return");
    }
}
