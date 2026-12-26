// Differential test: ZPathfinder3_vf131 (0x00599A90) against the original code.
#include "lab.h"
#include "../../src/engine/ZPathfinder3_vf131.cpp"

LAB_TEST(0x00599A90, 23, ZPathfinder3_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00599A90;
    lab::Twin<0x90> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t index = c.rng.below(3) == 0 ? 0u : (c.rng.coin() ? c.rng.below(10) : c.rng.u32());
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, index); });
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZPathfinder3_vf131(t.b, nullptr, index);
        c.eq32(o, m, "return");
        c.same(t, "post-state");
    }
}
