// Differential test: FUN_004a0850 (0x004A0850) against the original code. __thiscall, one stack argument (RET 4), no calls, no globals. The object holds a count (+0x96) and a pointer to
// a table of record pointers (+0xA6); each record is {a, b}. The search returns the first index with pos < b + a (signed compare, 32-bit wrapping sum) or count - 1. Driven: count 0 (EAX = -1),
// 1..6, positions below / on / above a record's sum, wrapping sums (0x7FFFFFFF + 1), negative values. A negative count is not driven (the original would walk off the table).
// EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004a0850.cpp"

LAB_TEST(0x004A0850, 60, FUN_004a0850) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x004A0850;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t tbl[8 * 4];
    alignas(16) uint8_t recs[8][16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    for (auto& r : recs) sc.add(r, sizeof r);
    const int32_t special[] = {0, 1, -1, 0x7FFFFFFF, (int32_t)0x80000000, 100, -100, 0x40000000};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        int32_t sums[8];
        for (int k = 0; k < 8; ++k) {
            lab::fill(c.rng, recs[k], sizeof recs[k]);
            int32_t a = (int32_t)c.rng.below(200) - 100, b = (int32_t)c.rng.below(200) - 100;
            if (c.rng.below(6) == 0) a = special[c.rng.below(8)];
            if (c.rng.below(6) == 0) b = special[c.rng.below(8)];
            lab::put32(recs[k], 0, (uint32_t)a);
            lab::put32(recs[k], 4, (uint32_t)b);
            sums[k] = (int32_t)((uint32_t)a + (uint32_t)b);
            lab::putp(tbl, 4 * k, recs[k]);
        }
        const uint32_t n = c.rng.below(9);                      // 0..8
        lab::put32(self, 0x96, n);
        lab::putp(self, 0xA6, tbl);
        int32_t pos;
        switch (c.rng.below(5)) {
            case 0: pos = sums[c.rng.below(8)]; break;
            case 1: pos = sums[c.rng.below(8)] - 1; break;
            case 2: pos = sums[c.rng.below(8)] + 1; break;
            case 3: pos = special[c.rng.below(8)]; break;
            default: pos = (int32_t)c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pos); }, [&] { return h2::impl::FUN_004a0850(self, nullptr, pos); });
    }
}
