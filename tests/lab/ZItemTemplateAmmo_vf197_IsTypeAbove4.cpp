// Differential test: ZItemTemplateAmmo_vf197_IsTypeAbove4 (0x004787E0) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf197_IsTypeAbove4.cpp"

LAB_TEST(0x004787E0, 15, ZItemTemplateAmmo_vf197_IsTypeAbove4) {
    typedef uint32_t(__thiscall * Fn)(void*);                          // the original sets all of EAX (0 or 1)
    const Fn original = (Fn)0x004787E0;
    alignas(16) uint8_t obj[0xA0];
    static const int32_t edge[] = {4, 5, 6, 0, -1, -5, 2147483647, (int32_t)0x80000000, 100, -100};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::put32(obj, 0x8C, c.rng.coin() ? (uint32_t)edge[c.rng.below(10)] : c.rng.u32());
        const uint32_t o = lab::Orig(c, [&] { return original(obj); });
        const uint32_t m = h2::impl::ZItemTemplateAmmo_vf197_IsTypeAbove4(obj, nullptr);
        c.eq32(o, m, "return");
    }
}
