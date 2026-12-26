// Differential test: CWeaponAmmo_Active (0x00560EB0) against the original code: AL = (byte != 0): `mov al,[ecx+0x11D] ; test al,al ; setnz al ; ret`. The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`;
// the full EAX is compared. The byte at this+0x11D is driven over 0, 1 and random values (the setnz result must be exactly 0 or 1).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/CWeaponAmmo_Active.cpp"

LAB_TEST(0x00560EB0, 12, CWeaponAmmo_Active) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00560EB0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x130];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t pick = c.rng.below(4);
        if (pick == 0) self[0x11D] = 0;
        else if (pick == 1) self[0x11D] = 1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CWeaponAmmo_Active(self, k); });
    }
}
