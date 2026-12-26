// Differential test: FUN_004c43a0 (0x004C43A0, qsort comparator `*a - *b`) against the original code. Both records live in one block; the cases include
// equal keys, the same record twice (a == b), wrap-around values (0x80000000 - 1, 0 - 0xFFFFFFFF) and random keys. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_004c43a0.cpp"

LAB_TEST(0x004C43A0, 13, FUN_004c43a0) {
    typedef uint32_t(__cdecl * Fn)(const void*, const void*);
    const Fn original = (Fn)0x004C43A0;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* a = blk + 4 * (c.rng.u32() % 8);
        uint8_t* b = blk + 0x20 + 4 * (c.rng.u32() % 8);
        switch (i % 4) {
            case 0: lab::put32(b, 0, lab::get32(a, 0)); break;                                          // equal keys
            case 1: b = a; break;                                                                         // the same record
            case 2: lab::put32(a, 0, special[(i / 4) % 5]); lab::put32(b, 0, special[(i / 20) % 5]); break;  // boundary keys
            default: break;                                                                               // random keys
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_004c43a0(a, b); });
    }
}
