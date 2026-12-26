// Differential test: FUN_0040d7d0 (0x0040D7D0) against the original code. thiscall(ECX = handle), no stack arguments; full EAX compared (0 or the table entry).
// Global fixture: 0x006A8C58 holds a pointer to a mock block whose +0x24 / +0x28 point at two 512-entry dword tables. The handle's index (low 18 bits) is kept < 512; the generation
// (handle >> 18) equals the table-1 entry's generation in about half of the cases (and differs by one bit in a quarter, to catch a masked compare).
#include "lab.h"
#include "../../src/engine/FUN_0040d7d0.cpp"

LAB_TEST(0x0040D7D0, 42, FUN_0040d7d0) {
    typedef uint32_t(__thiscall * Fn)(uint32_t);
    const Fn original = (Fn)0x0040D7D0;
    alignas(16) uint8_t sys[0x40];
    alignas(16) uint8_t tab1[512 * 4];
    alignas(16) uint8_t tab2[512 * 4];
    lab::Scene sc;
    sc.globalPtr(0x006A8C58, sys, sizeof sys);
    sc.add(tab1, sizeof tab1);
    sc.add(tab2, sizeof tab2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, sys, sizeof sys);
        lab::fill(c.rng, tab1, sizeof tab1);
        lab::fill(c.rng, tab2, sizeof tab2);
        lab::putp(sys, 0x24, tab1);
        lab::putp(sys, 0x28, tab2);
        const uint32_t idx = c.rng.below(512);
        uint32_t handle = (c.rng.u32() & 0xFFFC0000u) | idx;
        const uint32_t entry = lab::get32(tab1, idx * 4);
        switch (c.rng.below(4)) {
            case 0: case 1: handle = (entry & 0xFFFC0000u) | idx; break;                                   // generation matches
            case 2: handle = ((entry ^ (1u << (18 + c.rng.below(14)))) & 0xFFFC0000u) | idx; break;         // differs in one generation bit
            default: handle = (handle & 0xFFFC0000u) | idx; break;                                           // random generation
        }
        // the low 18 bits of the table-1 entry are ignored by the compare: make them random-but-different from the handle's index half the time
        lab::Both(c, sc, c.rng.u32(), [&] { return original(handle); }, [&] { return h2::impl::FUN_0040d7d0(handle, nullptr); });
    }
}
