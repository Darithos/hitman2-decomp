// Differential test: ZItemWeapon_vf212 (0x00475C30) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/ZItemWeapon_vf212.cpp"

LAB_TEST(0x00475C30, 13, ZItemWeapon_vf212) {
    typedef uint32_t(__thiscall* Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00475C30);
    const Fn original = th.as<Fn>();
    lab::Twin<0x100> t;
    static const uint32_t special[] = {0u, 1u, 0x7Fu, 0x80u, 0xFFu, 0xFFFFFF00u, 0xFFFFFFFFu, 0x12345600u};
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t v = (c.rng.below(3) == 0) ? special[c.rng.below(8)] : c.rng.u32();   // only the low byte is stored; upper bytes must be ignored
        const uint32_t k = c.rng.u32();                          // the caller's EAX on entry
        th.set(k);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a, v); });
        const uint32_t m = h2::impl::ZItemWeapon_vf212(t.b, k, v);
        c.eq32(o, m, "EAX (all 32 bits: caller's upper 24 bits + AL)");
        c.same(t, "post-state (byte stored at +0xF4)");
    }
}
