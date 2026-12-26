// Differential test: ZBoid_vf211 (0x004F63A0) against the original code.
#include "lab.h"
#include "../../src/engine/ZBoid_vf211.cpp"

LAB_TEST(0x004F63A0, 134, ZBoid_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = 0
    const Fn original = (Fn)0x004F63A0;
    lab::Twin<0x290> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t rm = h2::impl::ZBoid_vf211(t.b, nullptr);
        c.eq32(ro, rm, "return (EAX)");
        c.same(t, "post-state");
    }
}
