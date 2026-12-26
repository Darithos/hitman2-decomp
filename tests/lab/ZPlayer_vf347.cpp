// Differential test: ZPlayer_vf347 (0x0045F020) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf347.cpp"

LAB_TEST(0x0045F020, 78, ZPlayer_vf347) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0045F020;
    lab::Twin<0x5B1 + 4 * 16> t;
    for (int i = 0; i < 6000; ++i) {
        t.fill(c.rng);
        const uint32_t n = c.rng.below(11);                         // 0 = empty
        t.set32(0x5AD, n);
        for (uint32_t k = 0; k < 14; ++k) t.set32(0x5B1 + 4 * k, c.rng.below(6));   // few distinct values: duplicates and the last element are hit
        const uint32_t value = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(7);   // 6 is never in the array; sometimes a random miss
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, value); });
        const uint32_t m = h2::impl::ZPlayer_vf347(t.b, nullptr, value);
        c.eq32(o, m, "return");
        c.same(t, "post-state");
    }
}
