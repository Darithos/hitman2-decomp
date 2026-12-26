// Differential test: ZBoid_vf217 (0x004F6680) against the original code.
#include "lab.h"
#include "../../src/engine/ZBoid_vf217.cpp"

LAB_TEST(0x004F6680, 124, ZBoid_vf217) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);   // EAX = a3 (a4 != 0) or the old +0x211 (a4 == 0)
    const Fn original = (Fn)0x004F6680;
    lab::Twin<0x230> t;
    for (int i = 0; i < 6000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x211, 0);                       // no previous value
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.coin() ? 0u : c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, a1, a2, a3, a4); });
        const uint32_t rm = h2::impl::ZBoid_vf217(t.b, nullptr, a1, a2, a3, a4);
        c.eq32(ro, rm, "return (EAX)");
        c.same(t, "post-state");
    }
}
