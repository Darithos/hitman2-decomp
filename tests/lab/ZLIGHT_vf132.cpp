// Differential test: ZLIGHT_vf132 (0x0043A500) against the original code.
#include "lab.h"
#include "../../src/engine/ZLIGHT_vf132.cpp"

LAB_TEST(0x0043A500, 29, ZLIGHT_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);            // EAX = the new dword at +0x18
    const Fn original = (Fn)0x0043A500;
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(4)) {                                  // only the low byte counts: junk in the upper bytes must not matter
            case 0: arg &= ~0xFFu; break;
            case 1: arg = (arg & ~0xFFu) | 1; break;
            case 2: arg = (arg | 0xFFFFFF00u) & ~0xFFu; break;
            default: break;
        }
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, arg); });
        const uint32_t rm = h2::impl::ZLIGHT_vf132(t.b, nullptr, arg);
        c.eq32(ro, rm, "return (EAX)");
        c.same(t, "post-state");
    }
}
