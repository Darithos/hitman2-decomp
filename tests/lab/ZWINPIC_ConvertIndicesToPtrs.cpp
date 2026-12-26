// Differential test: ZWINPIC_ConvertIndicesToPtrs (0x004C46A0, __thiscall, no stack argument) against the original code. A table block holds the 8-byte records; this->0x38 = the count (0..6,
// sometimes 0 and 1), this->0x40 = the table, this->0x30 = the base. EAX = the loop counter (= the count; 0 for an empty table) is compared in full, and every table byte afterwards.
// Aliased cases: the table is placed so that record 0's pointer slot IS this->0x38 (the count): the store changes the count (new count = base + 40 * count = 0, 1 or 2), the loop must
// re-read it each iteration; for a new count of 2, record 1's slot is this->0x40 (the table pointer itself) and is rewritten too.
#include "lab.h"
#include "../../src/ui/ZWINPIC_ConvertIndicesToPtrs.cpp"

LAB_TEST(0x004C46A0, 49, ZWINPIC_ConvertIndicesToPtrs) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C46A0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t tbl[8 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        uint32_t n = c.rng.below(7);
        if ((i & 7) == 0) n = 0;
        if ((i & 7) == 1) n = 1;
        lab::put32(self, 0x38, n);
        lab::putp(self, 0x40, tbl);
        if ((i & 15) == 5) {           // aliased: record 0's pointer slot (table + 4) is this+0x38
            lab::put32(self, 0x38, 1);
            lab::putp(self, 0x40, self + 0x34);
            lab::put32(self, 0x30, 0xFFFFFFD8u + c.rng.below(3));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINPIC_ConvertIndicesToPtrs(self, nullptr); });
    }
}
