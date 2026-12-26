// Differential test: ZPlayer_vf265 (0x0045B830) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf265.cpp"

LAB_TEST(0x0045B830, 12, ZPlayer_vf265) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045B830;
    lab::Twin<0x450> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x440, 0x40000u ^ (c.rng.coin() ? 0u : 0xFFFFFFFFu));   // bit 18 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZPlayer_vf265(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
