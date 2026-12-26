// Differential test: ZItemTemplateWeapon_vf198_GetSecondsPerShot (0x00475630) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf198_GetSecondsPerShot.cpp"

LAB_TEST(0x00475630, 7, ZItemTemplateWeapon_vf198_GetSecondsPerShot) {
    typedef float(__thiscall* Fn)(void*);
    const Fn original = (Fn)0x00475630;
    lab::Twin<0x100> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(4) != 0) t.set32(0xDC, lab::specialF32(c.rng));   // zeros, +-1, denormal, huge, QNaN, SNaN, infinities
        const float o = lab::Orig(c, [&] { return original(t.a); });
        const float m = h2::impl::ZItemTemplateWeapon_vf198_GetSecondsPerShot(t.b, nullptr);
        uint32_t ob, mb;
        std::memcpy(&ob, &o, 4);
        std::memcpy(&mb, &m, 4);
        c.eq32(ob, mb, "ST0 as float bits");
        c.same(t, "post-state (getter writes nothing)");
    }
}
