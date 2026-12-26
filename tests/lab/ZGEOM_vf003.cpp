// Differential test: ZGEOM_vf003 (0x0043B920) against the original code.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf003.cpp"

LAB_TEST(0x0043B920, 9, ZGEOM_vf003) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043B920;
    lab::Twin<0x20> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x14, 0x20u << c.rng.below(2) ^ (c.rng.coin() ? 0u : 0xFFFFFFDFu));   // bit 5 alone / with everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZGEOM_vf003(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
