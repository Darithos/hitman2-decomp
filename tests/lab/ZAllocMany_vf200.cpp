// Differential test: ZAllocMany_vf200 (0x00461050) against the original code.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf200.cpp"

LAB_TEST(0x00461050, 24, ZAllocMany_vf200) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461050;
    lab::Twin<0x80> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x6E, 0);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZAllocMany_vf200(t.b, nullptr);
        c.eq32(o, m ? 1u : 0u, "return");                            // the original sets all of EAX (0 or 1)
        c.same(t, "post-state");
    }
}
