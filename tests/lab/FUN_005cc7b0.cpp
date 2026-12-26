// Differential test: FUN_005cc7b0 (0x005CC7B0) against the original code (__thiscall, two stack arguments, RET 8): red-black tree find. Tree: this+4 = root, this+8 = the sentinel node; nodes have
// left [+4], right [+8], signed key [+0xC]. Nodes are built as an acyclic DAG (links go to higher-numbered nodes or the sentinel) so the walk always ends; keys / the searched key come from a small
// set incl. INT_MIN / INT_MAX / negatives (the compare is signed: `jge`), the start node is 0 (use the root), a node or the sentinel itself. The full EAX (node or 0) is compared.
#include "lab.h"
#include "../../src/engine/FUN_005cc7b0.cpp"

LAB_TEST(0x005CC7B0, 58, FUN_005cc7b0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, uint32_t);
    const Fn original = (Fn)0x005CC7B0;
    alignas(16) uint8_t self[0x20], nodes[10][0x20];       // nodes[0..8] real, nodes[9] = the sentinel
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    static const uint32_t keys[8] = {0u, 1u, 0xFFFFFFFFu, 2u, 0xFFFFFFFEu, 0x80000000u, 0x7FFFFFFFu, 5u};
    auto P = [&](int i) { return (uint32_t)(uintptr_t)nodes[i]; };
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        for (int n = 0; n < 9; ++n) {
            const bool nilL = n == 8 || c.rng.below(3) == 0, nilR = n == 8 || c.rng.below(3) == 0;
            lab::put32(nodes[n], 4, nilL ? P(9) : P(n + 1 + (int)c.rng.below(8 - n)));
            lab::put32(nodes[n], 8, nilR ? P(9) : P(n + 1 + (int)c.rng.below(8 - n)));
            lab::put32(nodes[n], 0xC, keys[c.rng.below(8)]);
        }
        lab::put32(self, 4, c.rng.below(6) == 0 ? P(9) : P(0));
        lab::put32(self, 8, P(9));
        const int32_t key = (int32_t)(c.rng.below(2) ? keys[c.rng.below(8)] : lab::get32(nodes[c.rng.below(9)], 0xC));
        uint32_t start = 0;
        switch (c.rng.below(4)) { case 0: start = P(9); break; case 1: start = P(c.rng.below(9)); break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, start); }, [&] { return h2::impl::FUN_005cc7b0(self, nullptr, key, start); });
    }
}
