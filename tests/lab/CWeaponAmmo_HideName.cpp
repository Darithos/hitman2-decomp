// Differential test: CWeaponAmmo_HideName (0x005611B0) against the original code: `mov al,[esp+4] ; mov [ecx+0x11B],al ; ret 4`. The original is entered with a chosen EAX (lab::EaxThunk) and the same
// value is passed as `entryEax`; the full EAX (caller's upper bytes + the argument's low byte) and the byte written to this+0x11B are compared. The argument's upper bytes are random.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/CWeaponAmmo_HideName.cpp"

LAB_TEST(0x005611B0, 13, CWeaponAmmo_HideName) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005611B0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x130];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::CWeaponAmmo_HideName(self, k, v); });
    }
}
