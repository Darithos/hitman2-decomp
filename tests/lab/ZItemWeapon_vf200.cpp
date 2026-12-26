// Differential test: ZItemWeapon_vf200 (0x00475BF0) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemWeapon_vf200.cpp"

LAB_TEST(0x00475BF0, 13, ZItemWeapon_vf200) {
    typedef uint32_t(__thiscall* Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00475BF0;
    lab::Twin<0x100> t;
    static const uint32_t special[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x000000FFu, 0xFF000000u};
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t v = (c.rng.below(3) == 0) ? special[c.rng.below(7)] : c.rng.u32();
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, v); });
        const uint32_t m = h2::impl::ZItemWeapon_vf200(t.b, nullptr, v);
        c.eq32(o, m, "EAX (the argument)");
        c.same(t, "post-state (dword stored at +0x82)");
    }
}
