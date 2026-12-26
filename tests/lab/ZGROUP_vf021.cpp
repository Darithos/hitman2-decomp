// Differential test: ZGROUP_vf021 (0x00441540) against the original code.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf021.cpp"

LAB_TEST(0x00441540, 107, ZGROUP_vf021) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // EAX = the new *cur (or the old one on the end-marker paths)
    const Fn original = (Fn)0x00441540;
    enum { N = 6 };
    alignas(16) uint8_t self[0x60], cell[8], node[N][0x70], att[N][0x60], cls[N][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cell, sizeof cell);
    for (int k = 0; k < N; ++k) { sc.add(node[k], sizeof node[k]); sc.add(att[k], sizeof att[k]); sc.add(cls[k], sizeof cls[k]); }
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cell, sizeof cell);
        for (int k = 0; k < N; ++k) {
            lab::fill(c.rng, node[k], sizeof node[k]);
            lab::fill(c.rng, att[k], sizeof att[k]);
            lab::fill(c.rng, cls[k], sizeof cls[k]);
            // next sibling: only towards higher indices, so every walk terminates
            if (k + 1 < N && c.rng.below(4) != 0) lab::putp(node[k], 0x50, node[k + 1 + c.rng.below(N - 1 - k)]); else lab::put32(node[k], 0x50, 0);
            if (c.rng.below(3) == 0) lab::putp(node[k], 0x60, node[c.rng.below(N)]); else lab::put32(node[k], 0x60, 0);
            if (c.rng.below(3) != 0) lab::putp(node[k], 0x54, att[k]); else lab::put32(node[k], 0x54, 0);
            lab::putp(att[k], 0x0C, cls[k]);
            if (k + 1 < N && c.rng.coin()) lab::putp(att[k], 0x50, node[k + 1]); else lab::put32(att[k], 0x50, 0);
            lab::put32(cls[k], 0x23, (c.rng.u32() & ~0x100000u) | (c.rng.coin() ? 0x100000u : 0u));
        }
        const int start = (int)c.rng.below(N);
        lab::putp(cell, 0, node[start]);
        if (c.rng.below(3) == 0) lab::put32(self, 0x4C, 0);
        if (c.rng.below(3) == 0) lab::putp(self, 0x08, node[start]);                // *cur == end marker
        else if (c.rng.below(2) == 0) lab::putp(self, 0x08, node[c.rng.below(N)]);
        else lab::put32(self, 0x08, 0);
        sc.save();
        const uint32_t ro = lab::Orig(c, [&] { return original(self, cell); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZGROUP_vf021(self, nullptr, cell);
        c.eq32(ro, rm, "EAX at return");
        sc.compare(c, "post-state (*cur and every node unchanged otherwise)");
    }
}
