// Differential test: ZItemWeapon_vf211 (0x00476E60) against the original code.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf211.cpp"

LAB_TEST(0x00476E60, 28, ZItemWeapon_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // only AL is defined (the argument byte): compared with mask 0xFF
    const Fn original = (Fn)0x00476E60;
    alignas(16) uint8_t obj[0xC0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        uint32_t arg = c.rng.u32();
        if (c.rng.coin()) arg &= ~0xFFu;                 // low byte zero, upper bytes random: only AL counts
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, arg); }, [&] { return (uint32_t)h2::impl::ZItemWeapon_vf211(obj, nullptr, (uint8_t)arg); }, 0xFFu);
    }
}
