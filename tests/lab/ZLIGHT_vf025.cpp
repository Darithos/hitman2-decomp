// Differential test: ZLIGHT_vf025 (0x00442D20) against the original code.
#include "lab.h"
#include "../../src/engine/ZLIGHT_vf025.cpp"

LAB_TEST(0x00442D20, 20, ZLIGHT_vf025) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00442D20;
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZLIGHT_vf025(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
