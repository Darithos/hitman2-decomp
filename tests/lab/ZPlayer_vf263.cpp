// Differential test: ZPlayer_vf263 (0x0045B840) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf263.cpp"

LAB_TEST(0x0045B840, 29, ZPlayer_vf263) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045B840;
    static const uint32_t edge[] = {0, 0x10000, 0x6160, 0x6160 | 0x10000, 0x0100, 0x0040, 0x2000, 0x4000, 0x0020, 0x6000, 0xFFFFFFFF, 0xFFFE9E9F};
    lab::Twin<0x450> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x440, edge[c.rng.below(12)]);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = h2::impl::ZPlayer_vf263(t.b, nullptr);
        c.eq32(o, m, "return");                            // the original sets all of EAX (0 or 1)
        c.same(t, "post-state");
    }
}
