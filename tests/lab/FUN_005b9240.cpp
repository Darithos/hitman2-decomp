// Differential test: FUN_005b9240 (0x005B9240, __thiscall, one argument, RET 4) against the original code: the first node of the singly linked list at this+0x24 (link at node+0x30) whose
// dword at +0x20 equals a1, or 0. Lists of 0..6 nodes with keys drawn from a small set (duplicates, matches at every position, no match). EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b9240.cpp"

LAB_TEST(0x005B9240, 33, FUN_005b9240) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B9240;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[6][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int len = (int)c.rng.below(7);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::put32(nodes[k], 0x20, c.rng.below(5));
            lab::putp(nodes[k], 0x30, (k + 1 < len) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(self, 0x24, len ? (const void*)nodes[0] : nullptr);
        const uint32_t a1 = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b9240(self, nullptr, a1); });
    }
}
