// Differential test: ZItemTemplateWeapon_vf194_GetCanFireProjectiles (0x00475610) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf194_GetCanFireProjectiles.cpp"

LAB_TEST(0x00475610, 7, ZItemTemplateWeapon_vf194_GetCanFireProjectiles) {
    typedef uint32_t(__thiscall* Fn)(void*);
    lab::EaxThunk th(0x00475610);
    const Fn original = th.as<Fn>();
    lab::Twin<0x100> t;
    static const uint8_t special[] = {0x00, 0x01, 0x7F, 0x80, 0xFF};
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(3) == 0) t.set8(0xE0, special[c.rng.below(5)]);
        const uint32_t k = c.rng.u32();                          // the caller's EAX on entry
        th.set(k);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = h2::impl::ZItemTemplateWeapon_vf194_GetCanFireProjectiles(t.b, k);
        c.eq32(o, m, "EAX (all 32 bits: caller's upper 24 bits + AL)");
        c.same(t, "post-state (getter writes nothing)");
    }
}
