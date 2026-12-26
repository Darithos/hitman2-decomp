// Differential test: ZItemTemplateWeapon_vf202_GetNearRange (0x00475780) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf202_GetNearRange.cpp"

LAB_TEST(0x00475780, 7, ZItemTemplateWeapon_vf202_GetNearRange) {
    typedef float(__thiscall* Fn)(void*);
    const Fn original = (Fn)0x00475780;
    lab::Twin<0x100> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(4) != 0) t.set32(0xCC, lab::specialF32(c.rng));   // zeros, +-1, denormal, huge, QNaN, SNaN, infinities
        const float o = lab::Orig(c, [&] { return original(t.a); });
        const float m = h2::impl::ZItemTemplateWeapon_vf202_GetNearRange(t.b, nullptr);
        uint32_t ob, mb;
        std::memcpy(&ob, &o, 4);
        std::memcpy(&mb, &m, 4);
        c.eq32(ob, mb, "ST0 as float bits");
        c.same(t, "post-state (getter writes nothing)");
    }
}
