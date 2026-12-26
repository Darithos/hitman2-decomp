// Differential test: ZSHOTOBJ_vf132 (0x00487C90) against the original code.
#include "lab.h"
#include "../../src/engine/ZSHOTOBJ_vf132.cpp"

LAB_TEST(0x00487C90, 17, ZSHOTOBJ_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = a1 (the first argument)
    const Fn original = (Fn)0x00487C90;
    lab::Twin<0x40> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t x = c.rng.u32(), y = c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, x, y); });
        const uint32_t rm = h2::impl::ZSHOTOBJ_vf132(t.b, nullptr, x, y);
        c.eq32(ro, rm, "returns a1");
        c.same(t, "post-state");
    }
}
