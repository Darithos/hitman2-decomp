// Differential test: ZActor_vf336 (0x004654E0) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf336.cpp"

LAB_TEST(0x004654E0, 19, ZActor_vf336) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004654E0;
    lab::Twin<0x580> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t arg = c.rng.u32();
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, arg); });
        const uint32_t m = h2::impl::ZActor_vf336(t.b, nullptr, arg);
        c.eq32(o, m, "return");
        c.same(t, "post-state");
    }
}
