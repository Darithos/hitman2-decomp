// Differential test: ZBoid_vf214 (0x004F6620) against the original code.
#include "lab.h"
#include "../../src/engine/ZBoid_vf214.cpp"

LAB_TEST(0x004F6620, 94, ZBoid_vf214) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);             // EAX = the old +0x20D
    const Fn original = (Fn)0x004F6620;
    lab::Twin<0x230> t;
    for (int i = 0; i < 6000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x20D, 0);                       // no previous value
        const uint32_t a1 = c.rng.coin() ? 0u : c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, a1); });
        const uint32_t rm = h2::impl::ZBoid_vf214(t.b, nullptr, a1);
        c.eq32(ro, rm, "return (EAX)");
        c.same(t, "post-state");
    }
}
