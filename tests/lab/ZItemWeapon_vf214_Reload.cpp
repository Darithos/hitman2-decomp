// Differential test: ZItemWeapon_vf214_Reload (0x00477150) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf214_Reload.cpp"

LAB_TEST(0x00477150, 11, ZItemWeapon_vf214_Reload) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477150;
    lab::MockVT vt;
    vt.set(205, (void*)&lab::MockU32<205, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf214_Reload(self, nullptr); });
    }
}
