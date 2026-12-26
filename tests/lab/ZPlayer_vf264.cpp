// Differential test: ZPlayer_vf264 (0x0045B820) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf264.cpp"

LAB_TEST(0x0045B820, 12, ZPlayer_vf264) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045B820;
    lab::Twin<0x450> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x440, 0x400u ^ (c.rng.coin() ? 0u : 0xFFFFFFFFu));   // bit 10 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZPlayer_vf264(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
