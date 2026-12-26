// Differential test: ZAllocMany_vf194 (0x00422750) against the original code.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf194.cpp"

LAB_TEST(0x00422750, 19, ZAllocMany_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = the value stored at +0x08
    const Fn original = (Fn)0x00422750;
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t orBits = c.rng.u32(), andMask = (c.rng.below(4) == 0) ? 0xFFFFFFFFu : c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, orBits, andMask); });
        const uint32_t rm = h2::impl::ZAllocMany_vf194(t.b, nullptr, orBits, andMask);
        c.eq32(ro, rm, "returns the stored value (EAX)");
        c.same(t, "post-state");
    }
}
