// Differential test: ZItemWeapon_vf194 (0x00477D00) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf194.cpp"

LAB_TEST(0x00477D00, 107, ZItemWeapon_vf194) {
    typedef bool(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00477D00;
    alignas(16) uint8_t obj[0xA0], out[16];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, out, sizeof out);
        // each component: usually zero (so the later comparisons are reached), otherwise an interesting float
        for (size_t off : {0x86u, 0x8Au, 0x8Eu})
            lab::put32(obj, off, c.rng.below(3) != 0 ? (c.rng.coin() ? 0u : 0x80000000u) : lab::specialF32(c.rng));
        sc.save();
        const bool o = lab::Orig(c, [&] { return original(obj, out); });
        sc.keepOrig();
        const bool m = h2::impl::ZItemWeapon_vf194(obj, nullptr, out);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state (out vector, object unchanged)");
    }
}
