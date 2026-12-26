// Differential test: ZTRACKLNKHM2_vf409 (0x005096C0) against the original code.
#include "lab.h"
#include "../../src/engine/ZTRACKLNKHM2_vf409.cpp"

LAB_TEST(0x005096C0, 12, ZTRACKLNKHM2_vf409) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005096C0;
    lab::Twin<0x7B0> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set8(0x7A3, (uint8_t)(0x10u ^ (c.rng.coin() ? 0u : 0xFFu)));      // bit 4 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZTRACKLNKHM2_vf409(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
