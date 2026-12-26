// Differential test: CWeaponAmmo_SetModified (0x005611C0, __thiscall, one byte stack argument, RET 4) against the original code. Nine pointer fields of this (+0x172, 0x176, 0xFA, 0x182, 0x186, 0x102, 0x17A,
// 0x17E, 0xFE, overlapping dwords at unaligned offsets, so the pointers are written in the order the original reads them) point at nine separate blocks whose byte +0x95 receives the argument's low byte; the
// argument's upper bits are random junk. The original never writes EAX except AL: it is called through lab::EaxThunk with a random entry EAX K and the reimplementation takes the same K as entryEax; EAX compared in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/weapons/CWeaponAmmo_SetModified.cpp"

LAB_TEST(0x005611C0, 115, CWeaponAmmo_SetModified) {
    lab::EaxThunk th(0x005611C0);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t sub[9][0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& s : sub) sc.add(s, sizeof s);
    static const uint32_t offs[9] = {0x172, 0x176, 0xFA, 0x182, 0x186, 0x102, 0x17A, 0x17E, 0xFE};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& s : sub) lab::fill(c.rng, s, sizeof s);
        for (int k = 0; k < 9; ++k) lab::putp(self, offs[k], sub[k]);      // the nine pointer dwords do not overlap
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::CWeaponAmmo_SetModified(self, k, a); });
    }
}
