// Differential test: ZItemTemplateWeapon_vf224_GetSoundChamberClick (0x00474F50) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf224_GetSoundChamberClick.cpp"

LAB_TEST(0x00474F50, 7, ZItemTemplateWeapon_vf224_GetSoundChamberClick) {
    typedef uint32_t(__thiscall* Fn)(void*);
    const Fn original = (Fn)0x00474F50;
    lab::Twin<0x100> t;
    static const uint32_t special[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x000000FFu, 0xFF000000u};
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(3) == 0) t.set32(0xB0, special[c.rng.below(7)]);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = h2::impl::ZItemTemplateWeapon_vf224_GetSoundChamberClick(t.b, nullptr);
        c.eq32(o, m, "EAX (full dword)");
        c.same(t, "post-state (getter writes nothing)");
    }
}
