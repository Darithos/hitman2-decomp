// Differential test: ZOnScreenDisplay_SetAmmoNum (0x00563540, RET 4): stores through two per-slot pointers chosen by the index at this+0x611 (signed test, -1 and below skip).
// The slot pointers aim at scratch dwords; in the alias cases the first pointer aims at this+0x611 itself (the original re-reads the index after the store). No calls, no globals.
#include "lab.h"
#include "../../src/weapons/ZOnScreenDisplay_SetAmmoNum.cpp"

LAB_TEST(0x00563540, 66, ZOnScreenDisplay_SetAmmoNum) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00563540;
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t scratch[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scratch, sizeof scratch);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scratch, sizeof scratch);
        const uint32_t pick = c.rng.below(8);
        int32_t idx = (pick == 0) ? -1 : (pick == 1) ? (int32_t)(0x80000000u | c.rng.u32()) : (pick == 2) ? 0 : (int32_t)c.rng.below(4);
        uint32_t num = c.rng.u32();
        for (int k = 0; k < 4; ++k) {
            lab::putp(self, 0x1D9 + 0x2C * k, scratch + 16 * k);
            lab::putp(self, 0x205 + 0x2C * k, scratch + 0x80 + 16 * k);
        }
        if (idx >= 0 && idx < 4 && c.rng.below(4) == 0) {               // alias: the first store lands on this+0x611, the second pointer is chosen by the new index
            lab::putp(self, 0x1D9 + 0x2C * idx, self + 0x611);
            num = c.rng.below(4);
        }
        std::memcpy(self + 0x611, &idx, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, num); }, [&] { return h2::impl::ZOnScreenDisplay_SetAmmoNum(self, nullptr, num); });
    }
}
