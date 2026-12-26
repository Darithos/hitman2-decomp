// Differential test: ZItemAmmo_vf194 (0x004784A0) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemAmmo_vf194.cpp"

LAB_TEST(0x004784A0, 21, ZItemAmmo_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX = amount (the argument)
    const Fn original = (Fn)0x004784A0;
    alignas(16) uint8_t obj[0xA0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t amount = c.rng.below(4) == 0 ? 0xFFFFFFFFu - c.rng.below(3) : c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(obj, amount); }, [&] { return h2::impl::ZItemAmmo_vf194(obj, nullptr, amount); });
    }
}
