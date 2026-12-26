// Differential test: ZSlider_vf207 (0x004C3520) against the original code. EAX = n - 1 (the decremented argument).
#include "lab.h"
#include "../../src/engine/ZSlider_vf207.cpp"

LAB_TEST(0x004C3520, 34, ZSlider_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x004C3520;
    static const int32_t edge[] = {1, 2, 0, -1, 0x7FFFFFFF, (int32_t)0x80000000, 3, 10, 100};
    lab::Twin<0xC0> t;
    for (int i = 0; i < 6000; ++i) {
        t.fill(c.rng);
        const int32_t n = c.rng.coin() ? edge[c.rng.below(9)] : (int32_t)c.rng.u32() >> (int)c.rng.below(32);
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, n); });
        const uint32_t rm = h2::impl::ZSlider_vf207(t.b, nullptr, n);
        c.eq32(ro, rm, "return (n - 1)");
        c.same(t, "post-state");
    }
}
