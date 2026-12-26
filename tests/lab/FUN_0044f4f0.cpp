// Differential test: FUN_0044f4f0 (0x0044F4F0), __thiscall without stack argument, no calls, no globals. The object holds the record pointer [this+0], a position [this+4] and an end mark [this+8] (equal in about half of the cases);
// the six records form a chain through +0xC (next record or null) and carry a flag byte at +8 (0..5: bit 0 test, `< 2` loop test). All five exits and both branches of the final bit test are driven; the objects after the call
// (cursor fields and records) are compared and EAX in full.
#include "lab.h"
#include "../../src/engine/FUN_0044f4f0.cpp"

LAB_TEST(0x0044F4F0, 83, FUN_0044f4f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044F4F0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recs[6][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& r : recs) sc.add(r, sizeof r);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, recs[k], sizeof recs[k]);
            recs[k][8] = static_cast<uint8_t>(c.rng.below(6) == 0 ? c.rng.below(256) : c.rng.below(6));
            if (c.rng.below(5) == 0 || k == 5) lab::put32(recs[k], 0xC, 0); else lab::putp(recs[k], 0xC, recs[k + 1 + c.rng.below(5 - k)]);
        }
        if (c.rng.below(8) == 0) lab::put32(self, 0, 0); else lab::putp(self, 0, recs[c.rng.below(3)]);
        if (c.rng.below(2) == 0) lab::put32(self, 8, lab::get32(self, 4));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0044f4f0(self, nullptr); });
    }
}
