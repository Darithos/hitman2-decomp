// Differential test: ZHITMAN2_vf285 (0x0051E690) against the original code.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf285.cpp"

LAB_TEST(0x0051E690, 12, ZHITMAN2_vf285) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051E690;
    lab::Twin<0x1270> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set8(0x125E, 0);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZHITMAN2_vf285(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
