// Differential test: FUN_0059c4d0 (0x0059C4D0, __thiscall RET 4, one argument = pointer to three 16-bit deltas) against the original code.
// The tree object (this[0]) holds: +0x29 word row stride (0..3), +0x47 row count (-2..8), +0x53 node array (16 nodes of 0x16 bytes, every word 0..15), +0x59 cell records
// (16 records of 12 bytes: +4 node index 0..15, +6 occupancy 0..3, 0 a quarter of the time), +0x71 a 64-dword bitmap (all zero a third of the time). The indices are
// kept small so every pointer the original builds stays inside the blocks. Deltas: zero, small, or random (so the climb runs 0..15 levels). The cell this[0x16] is 0..15.
// The caller's EAX is randomised through lab::EaxThunk for the original only (it reaches no observable output: see the header of the source). EAX compared in full
// (bits 16..31 = the high half of a block pointer). Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0059c4d0.cpp"

LAB_TEST(0x0059C4D0, 462, FUN_0059c4d0) {
    lab::EaxThunk th(0x0059C4D0);
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t delta[0x8];
    alignas(16) uint8_t map[0x80];
    alignas(16) uint8_t nodes[16 * 0x16 + 8];
    alignas(16) uint8_t recs[16 * 12 + 8];
    alignas(16) uint8_t bmp[64 * 4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(delta, sizeof delta);
    sc.add(map, sizeof map);
    sc.add(nodes, sizeof nodes);
    sc.add(recs, sizeof recs);
    sc.add(bmp, sizeof bmp);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, delta, sizeof delta);
        lab::fill(c.rng, map, sizeof map);
        for (size_t k = 0; k + 1 < sizeof nodes; k += 2) { nodes[k] = (uint8_t)c.rng.below(16); nodes[k + 1] = 0; }
        lab::fill(c.rng, recs, sizeof recs);
        for (int r = 0; r < 16; ++r) {
            recs[r * 12 + 4] = (uint8_t)c.rng.below(16); recs[r * 12 + 5] = 0;
            recs[r * 12 + 6] = (uint8_t)(c.rng.below(4) ? c.rng.below(4) : 0); recs[r * 12 + 7] = 0;
        }
        if (c.rng.below(3)) lab::fill(c.rng, bmp, sizeof bmp); else memset(bmp, 0, sizeof bmp);
        lab::putp(self, 0, map);
        self[0x16] = (uint8_t)c.rng.below(16); self[0x17] = 0;
        map[0x29] = (uint8_t)c.rng.below(4); map[0x2A] = 0;
        lab::put32(map, 0x47, (uint32_t)((int)c.rng.below(11) - 2));
        lab::putp(map, 0x53, nodes);
        lab::putp(map, 0x59, recs);
        lab::putp(map, 0x71, bmp);
        switch (c.rng.below(4)) {
            case 0: memset(delta, 0, sizeof delta); break;
            case 1: for (int k = 0; k < 6; k += 2) { delta[k] = (uint8_t)(c.rng.below(16) - 8); delta[k + 1] = (uint8_t)(delta[k] & 0x80 ? 0xFF : 0); } break;
            default: break;
        }
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, delta); }, [&] { return h2::impl::FUN_0059c4d0(self, nullptr, delta); });
    }
}
