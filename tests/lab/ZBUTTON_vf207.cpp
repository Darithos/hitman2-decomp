// Differential test: ZBUTTON_vf207 (0x004BEC00) against the original code.
#include "lab.h"
#include "../../src/ui/ZBUTTON_vf207.cpp"

LAB_TEST(0x004BEC00, 9, ZBUTTON_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BEC00;
    lab::Twin<0x80> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x70, 0x10u ^ (c.rng.coin() ? 0u : 0xFFFFFFFFu));      // bit 4 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZBUTTON_vf207(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
