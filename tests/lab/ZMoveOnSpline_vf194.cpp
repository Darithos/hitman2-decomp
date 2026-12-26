// Differential test: ZMoveOnSpline_vf194 (0x005933D0) against the original code.
#include "lab.h"
#include "../../src/player/ZMoveOnSpline_vf194.cpp"

LAB_TEST(0x005933D0, 23, ZMoveOnSpline_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);       // EAX = the first argument
    const Fn original = (Fn)0x005933D0;
    lab::Twin<0x1A0> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t x = c.rng.u32(), y = c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, x, y); });
        const uint32_t rm = h2::impl::ZMoveOnSpline_vf194(t.b, nullptr, x, y);
        c.eq32(ro, rm, "returns its first argument");
        c.same(t, "post-state");
    }
}
