// Differential test: ZCAMERA_vf143 (0x00434820) against the original code.
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf143.cpp"

LAB_TEST(0x00434820, 14, ZCAMERA_vf143) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00434820;
    lab::Twin<0x50> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (i & 1) t.set32(0x44, 0x20u ^ (c.rng.coin() ? 0u : 0xFFFFFFFFu));   // bit 5 alone / everything else
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = h2::impl::ZCAMERA_vf143(t.b, nullptr);
        c.eq32(o, m, "return");                            // the original writes all of EAX (0 or 1)
        c.same(t, "post-state");
    }
}
