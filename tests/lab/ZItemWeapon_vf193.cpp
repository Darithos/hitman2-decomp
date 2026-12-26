// Differential test: ZItemWeapon_vf193 (0x00476FA0) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf193.cpp"

LAB_TEST(0x00476FA0, 33, ZItemWeapon_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);          // EAX = v[2] (read after the first two stores)
    const Fn original = (Fn)0x00476FA0;
    alignas(16) uint8_t obj[0xA0], src[16];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, src, sizeof src);
        const void* v = src;
        if (c.rng.below(6) == 0) v = obj + 0x84 + 4 * c.rng.below(3);   // source overlapping the destination: copy order matters
        lab::Both(c, sc, 0, [&] { return original(obj, v); }, [&] { return h2::impl::ZItemWeapon_vf193(obj, nullptr, v); });
    }
}
