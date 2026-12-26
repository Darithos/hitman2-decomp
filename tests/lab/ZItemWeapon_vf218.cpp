// Differential test: ZItemWeapon_vf218 (0x00477280) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf218.cpp"

LAB_TEST(0x00477280, 25, ZItemWeapon_vf218) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477280;
    lab::MockVT vt;
    vt.set(63, (void*)&lab::MockU32<63, uint32_t>::fn);
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf218(self, nullptr); });
    }
}
