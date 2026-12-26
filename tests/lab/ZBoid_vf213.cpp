// Differential test: ZBoid_vf213 (0x004F65C0) against the original code.
#include "lab.h"
#include "../../src/engine/ZBoid_vf213.cpp"

LAB_TEST(0x004F65C0, 94, ZBoid_vf213) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX = the old value of +0x209 (compared in full)
    const Fn original = (Fn)0x004F65C0;
    lab::Twin<0x230> t;
    for (int i = 0; i < 6000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x209, 0);                       // no previous value
        const uint32_t a1 = c.rng.coin() ? 0u : c.rng.u32();
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, a1); });
        const uint32_t m = h2::impl::ZBoid_vf213(t.b, nullptr, a1);
        c.eq32(o, m, "return (EAX)");
        c.same(t, "post-state");
    }
}
