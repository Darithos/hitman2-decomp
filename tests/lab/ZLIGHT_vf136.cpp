// Differential test: ZLIGHT_vf136 (0x0043A560) against the original code.
#include "lab.h"
#include "../../src/engine/ZLIGHT_vf136.cpp"

LAB_TEST(0x0043A560, 9, ZLIGHT_vf136) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043A560;
    lab::Twin<0x20> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x18, 0x10u ^ (c.rng.coin() ? 0u : 0xFFFFFFFFu));  // bit 4 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZLIGHT_vf136(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
