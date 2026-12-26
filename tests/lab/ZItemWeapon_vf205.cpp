// Differential test: ZItemWeapon_vf205 (0x00476F80) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf205.cpp"

LAB_TEST(0x00476F80, 29, ZItemWeapon_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00476F80;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockZ<206>::fn);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value); }, [&] { return h2::impl::ZItemWeapon_vf205(self, nullptr, value); });
    }
}
