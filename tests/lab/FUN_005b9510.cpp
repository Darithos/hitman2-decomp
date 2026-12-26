// Differential test: FUN_005b9510 (0x005B9510, __thiscall, one stack argument = user pointer, RET 4) against the original code. No calls, no globals. The null-pointer path never writes EAX:
// the original is run through lab::EaxThunk with a random entry EAX and ours gets it as `entryEax`; every other path leaves a path-specific EAX (table walk pointer, new record, last record
// address or length) which is compared in full. The free-block table (separate 0x100-byte block, up to 6 records, capacity n..n+3) holds records that touch the freed block (following it,
// preceding it, both: the double-merge path with its "moved last record" / "merged record was the last" outcomes), plain records, and a full table (no append); the block itself sits in a
// heap block (header size dword in front of the user pointer). The table pointer is never null (an append through a null table would write page 0).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b9510.cpp"

LAB_TEST(0x005B9510, 162, FUN_005b9510) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005B9510);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x100];
    alignas(16) uint8_t heap[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(heap, sizeof heap);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, heap, sizeof heap);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const bool isNull = c.rng.below(12) == 0;
        const uint32_t a = isNull ? 0u : (uint32_t)(uintptr_t)heap + 4 + 4 * c.rng.below(40);
        const uint32_t blk = a - 4;
        const uint32_t sz = c.rng.below(4) == 0 ? c.rng.below(100) * 4 : 8 + 8 * c.rng.below(4);
        if (!isNull) lab::put32(heap, blk - (uint32_t)(uintptr_t)heap, sz);
        const uint32_t n = c.rng.below(10) == 0 ? 0 : 1 + c.rng.below(6);
        for (uint32_t r = 0; r < n; ++r) {
            const uint32_t len = 8 * (1 + c.rng.below(5));
            switch (c.rng.below(5)) {
                case 0: lab::put32(tab, r * 8, blk + sz); lab::put32(tab, r * 8 + 4, len); break;                   // follows the block
                case 1: lab::put32(tab, r * 8, blk - len); lab::put32(tab, r * 8 + 4, len); break;                  // precedes the block
                case 2: lab::put32(tab, r * 8, blk + sz); lab::put32(tab, r * 8 + 4, c.rng.below(40)); break;
                default: break;                                                                                     // random record
            }
        }
        lab::putp(self, 0, tab);
        lab::put32(self, 8, n);
        lab::put32(self, 4, c.rng.below(5) == 0 ? n : n + c.rng.below(4));                                          // capacity: sometimes full
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005b9510(self, k, a); });
    }
}
