// Differential test: ZOffsetAlloc_Free (0x005B06D0, __thiscall(lOffset, lSize), RET 8) against the original code. A free table of 8-byte (offset, size) records ([this+4] = table, [this+8] = count). Small values so that
// adjacency happens: records are forced to start at lOffset+lSize and / or to end at lOffset (in either order in the table), so that every path runs: grow downwards then merge a record that ends at lOffset, grow upwards
// then merge a record that starts at the end, the scan running out after a grow (last record or not), no neighbour (append), empty table. EAX (a pointer into the table, or its base) and the table block are compared.
#include "lab.h"
#include "../../src/engine/ZOffsetAlloc_Free.cpp"

LAB_TEST(0x005B06D0, 288, ZOffsetAlloc_Free) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B06D0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t n = c.rng.below(9);
        lab::putp(self, 4, tab);
        lab::put32(self, 8, n);
        const uint32_t lOffset = 4 + c.rng.below(40);
        const uint32_t lSize = c.rng.below(10);
        const uint32_t end = lOffset + lSize;
        for (uint32_t r = 0; r < 16; ++r) {
            lab::put32(tab, r * 8, c.rng.below(60) + 100 * c.rng.below(2));
            lab::put32(tab, r * 8 + 4, c.rng.below(5));
        }
        if (n > 0 && c.rng.below(2)) lab::put32(tab, c.rng.below(n) * 8, end);                 // a record that starts where the range ends
        if (n > 0 && c.rng.below(2)) {                                                          // a record that ends where the range starts
            const uint32_t k = c.rng.below(n), sz = c.rng.below(4);
            lab::put32(tab, k * 8, lOffset - sz);
            lab::put32(tab, k * 8 + 4, sz);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lOffset, lSize); }, [&] { return h2::impl::ZOffsetAlloc_Free(self, nullptr, lOffset, lSize); });
    }
}
