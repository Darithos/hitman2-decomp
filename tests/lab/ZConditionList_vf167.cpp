// Differential test: ZConditionList_vf167 (0x0046CA80) against the original code. Signalling NaNs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ZConditionList_vf167.cpp"

LAB_TEST(0x0046CA80, 125, ZConditionList_vf167) {
    typedef float(__stdcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);     // `this` is not used: the call needs no ECX
    const Fn original = (Fn)0x0046CA80;
    for (int i = 0; i < 24000; ++i) {
        uint32_t a[4];
        const uint32_t mode = c.rng.below(4);
        for (int k = 0; k < 4; ++k) {
            float f;
            if (mode == 0) f = (float)((int)c.rng.below(7) - 3);                       // small integers: all the equality / ordering combinations
            else if (mode == 1) f = c.rng.f(-10.0f, 10.0f);
            else if (mode == 2) f = (k == 0 ? c.rng.f(-1.0f, 6.0f) : (float)k * 1.5f + c.rng.f(-0.2f, 0.2f));   // a2 < a3 < a4 mostly, a1 anywhere
            else { memcpy(&f, &(a[k] = lab::specialF32q(c.rng)), 4); }
            if (mode != 3) memcpy(&a[k], &f, 4);
        }
        const float o = lab::Orig(c, [&] { return original(a[0], a[1], a[2], a[3]); });
        const float m = h2::impl::ZConditionList_vf167(nullptr, nullptr, a[0], a[1], a[2], a[3]);
        c.eqF(o, m, "return");
    }
}
