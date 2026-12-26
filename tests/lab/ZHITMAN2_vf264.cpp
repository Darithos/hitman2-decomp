// Differential test: ZHITMAN2_vf264 (0x00511B50) against the original code.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf264.cpp"

LAB_TEST(0x00511B50, 27, ZHITMAN2_vf264) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00511B50;
    lab::Twin<0xB80> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        switch (c.rng.below(5)) {                                    // each bit alone, both, neither
            case 0: t.set32(0xB69, 0); t.set32(0x440, 0); break;
            case 1: t.set32(0xB69, 2); t.set32(0x440, 0); break;
            case 2: t.set32(0xB69, 0); t.set32(0x440, 0x400); break;
            case 3: t.set32(0xB69, 0xFFFFFFFD); t.set32(0x440, 0xFFFFFBFF); break;   // everything else set
            default: break;
        }
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZHITMAN2_vf264(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
