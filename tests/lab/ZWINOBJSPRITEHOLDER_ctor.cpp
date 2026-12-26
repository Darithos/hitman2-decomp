// Differential test: ZWINOBJSPRITEHOLDER_ctor (0x005AE590) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_ctor.cpp"

LAB_TEST(0x005AE590, 38, ZWINOBJSPRITEHOLDER_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AE590;
    lab::Twin<0x30> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_ctor(t.b, nullptr);
        c.eq32(o, (uint32_t)(uintptr_t)t.a, "original returns this");
        c.eq32(m, (uint32_t)(uintptr_t)t.b, "mine returns this");
        c.same(t, "post-state");
    }
}
