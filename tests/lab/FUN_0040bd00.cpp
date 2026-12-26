// Differential test: FUN_0040bd00 (0x0040BD00) against the original code. thiscall, one stack argument (RET 4), full EAX compared.
// A record table of 8 x 12 bytes is linked from this+8; the count at this+0xC is 0..8 (0 = the empty case); the key is random, equal to some record's dword at +4
// (also records beyond the count, to show the loop stops at the count) or equal to the first/last record.
#include "lab.h"
#include "../../src/engine/FUN_0040bd00.cpp"

LAB_TEST(0x0040BD00, 50, FUN_0040bd00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040BD00;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t table[8 * 12 + 16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        const uint32_t count = c.rng.below(9);
        lab::put32(self, 0x0C, count);
        lab::putp(self, 0x08, table);
        uint32_t key = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: break;                                                       // random: usually not found
            case 1: key = lab::get32(table, 12 * c.rng.below(8) + 4); break;     // some record (maybe beyond the count)
            case 2: key = lab::get32(table, 4); break;                           // the first record
            case 3: if (count) key = lab::get32(table, 12 * (count - 1) + 4); break;   // the last counted record
            default: { const uint32_t j = c.rng.below(8); lab::put32(table, 12 * j + 4, key); } break;   // plant the key at a random record
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_0040bd00(self, nullptr, key); });
    }
}
