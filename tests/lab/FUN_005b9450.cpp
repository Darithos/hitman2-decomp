// Differential test: FUN_005b9450 (0x005B9450, __thiscall, no stack argument, plain RET) against the original code. [this] points at a table of 0..8 8-byte records (random bytes),
// [this+8] is the record count (0..8), [this+0xC] is the sum of the records' second dwords about half of the time (sete al = 1), random otherwise. The original is entered with a random
// EAX K (lab::EaxThunk), ours gets K as entryEax: the full EAX is compared (n == 0 returns K with only AL replaced; else the loop's record pointer with AL replaced).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b9450.cpp"

LAB_TEST(0x005B9450, 32, FUN_005b9450) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005B9450);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x48];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t n = c.rng.below(9);
        lab::putp(self, 0, tab);
        lab::put32(self, 8, n);
        if (c.rng.coin()) {
            uint32_t s = 0;
            for (uint32_t k = 0; k < n; ++k) s += lab::get32(tab, 4 + 8 * k);
            lab::put32(self, 0xC, s);
        } else if (n == 0 && c.rng.coin()) {
            lab::put32(self, 0xC, 0);
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b9450(self, k); });
    }
}
