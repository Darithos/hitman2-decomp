// Differential test: ZWINOBJSPRITEHOLDER_vf024 (0x005AE4A0) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf024.cpp"

LAB_TEST(0x005AE4A0, 16, ZWINOBJSPRITEHOLDER_vf024) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AE4A0;
    lab::Twin<16> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(4) == 0) t.set32(0x4, c.rng.below(8));      // small counts
        if (c.rng.below(8) == 0) t.set32(0x4, 0xFFFFFFFFu);         // wraps
        const uint32_t o = lab::Orig(c, [&] { return original(nullptr, t.a); });
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf024(nullptr, nullptr, t.b);
        c.eq32(o, m, "return");
        c.same(t, "post-state");
    }
}
