// Differential test: FUN_005b02f0 (0x005B02F0, __thiscall, one stack argument, RET 4). mask = [this+0x10] is kept small (0..15, so the table index (mask & x) stays inside a 16-entry table);
// x is a full 32-bit value; the table entry is steered so that `entry & ~mask == ~mask & x` holds about a third of the time (the SETZ taken) and fails otherwise (including a one-bit difference).
// EAX is compared in FULL: only AL is written by the original, bits 8..31 are `~mask & x`.
#include "lab.h"
#include "../../src/engine/FUN_005b02f0.cpp"

LAB_TEST(0x005B02F0, 33, FUN_005b02f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B02F0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[16 * 4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t mask = c.rng.below(16);
        const uint32_t x = c.rng.u32();
        lab::putp(self, 4, tab);
        lab::put32(self, 0x10, mask);
        const uint32_t idx = mask & x;
        const uint32_t k = ~mask & x;
        const uint32_t pick = c.rng.below(3);
        if (pick == 0) lab::put32(tab, idx * 4, k | (c.rng.u32() & mask));              // equal after masking
        else if (pick == 1) lab::put32(tab, idx * 4, (k ^ (1u << c.rng.below(32))) | (c.rng.u32() & mask));   // one bit off (when the flipped bit is inside the mask the compare may still hold)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x); }, [&] { return h2::impl::FUN_005b02f0(self, nullptr, x); });
    }
}
