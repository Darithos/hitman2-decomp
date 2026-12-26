// Differential test: FUN_005ccc00 (0x005CCC00, __thiscall, one stack argument, RET 4) against the original code; entryEax (the original through lab::EaxThunk);
// EAX compared in full. Fixtures: the tree object (+4 root = node 0, or x itself an eighth of the time; +8 nil = the last node) and an arena of 10 nodes
// (parent / left / right / colour byte +0x10). Parents always point to a lower-numbered node (node 0's parent and the nil's parent = node 0 or nil), children
// anywhere in the arena (nil included), colours 0 / 1 (sometimes 2..255), so the walk up the tree ends and every case (both sides, the red sibling rotation,
// the recolour, the inner and outer rotations, root / left / right parent links, nil links) is reached. The whole arena is scene-compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ccc00.cpp"

namespace {
constexpr int Rb_N = 10, Rb_S = 0x18;
alignas(16) uint8_t Rb_tree[0x10], Rb_nodes[Rb_N * Rb_S];
uint8_t* Rb_node(int i) { return Rb_nodes + i * Rb_S; }
}

LAB_TEST(0x005CCC00, 588, FUN_005ccc00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005CCC00);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.add(Rb_tree, sizeof Rb_tree);
    sc.add(Rb_nodes, sizeof Rb_nodes);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, Rb_tree, sizeof Rb_tree);
        lab::fill(c.rng, Rb_nodes, sizeof Rb_nodes);
        const int nil = Rb_N - 1;
        for (int k = 0; k < Rb_N; ++k) {
            uint8_t* n = Rb_node(k);
            int par;
            if (k == 0 || k == nil) par = c.rng.coin() ? 0 : nil;
            else par = (int)c.rng.below((uint32_t)k);
            lab::putp(n, 0, Rb_node(par));
            lab::putp(n, 4, Rb_node((int)c.rng.below(Rb_N)));
            lab::putp(n, 8, Rb_node((int)c.rng.below(Rb_N)));
            // make the parent / child relation consistent half of the time, so both `x == parent->left` sides happen
            if (k != 0 && k != nil && c.rng.coin()) lab::putp(Rb_node(par), c.rng.coin() ? 4 : 8, n);
            const uint32_t r = c.rng.below(16);
            n[0x10] = (uint8_t)(r < 7 ? 0 : r < 15 ? 1 : 2 + c.rng.below(254));
        }
        const int xi = 1 + (int)c.rng.below(Rb_N - 1);
        lab::putp(Rb_tree, 4, c.rng.below(8) == 0 ? Rb_node(xi) : Rb_node(0));
        lab::putp(Rb_tree, 8, Rb_node(nil));
        if (c.rng.below(3) != 0) Rb_node(xi)[0x10] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Rb_tree, Rb_node(xi)); },
                  [&] { return h2::impl::FUN_005ccc00(Rb_tree, k, Rb_node(xi)); });
    }
}
