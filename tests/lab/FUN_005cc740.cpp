// Differential test: FUN_005cc740 (0x005CC740, __thiscall, one stack argument = the new node, RET 4). Binary-search-tree insert position: this+4 = root, this+8 = nil node, node +0 parent,
// +4 left, +8 right, +0xC signed key. Random acyclic trees of 0..6 nodes (child links point to later nodes or nil) with keys from a small signed pool (ties, negatives, extremes); the new node
// has a key from the same pool. EAX = the nil pointer on every path (full EAX compared); every block (head, nil, nodes, new node) is compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005cc740.cpp"

LAB_TEST(0x005CC740, 98, FUN_005cc740) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CC740;
    alignas(16) uint8_t head[0x20];
    alignas(16) uint8_t nil[0x20];
    alignas(16) uint8_t nodes[6][0x20];
    alignas(16) uint8_t fresh[0x20];
    lab::Scene sc;
    sc.add(head, sizeof head);
    sc.add(nil, sizeof nil);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sc.add(fresh, sizeof fresh);
    static const int32_t pool[] = {-3, -1, 0, 1, 2, 3, (int32_t)0x80000000, 0x7FFFFFFF};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, head, sizeof head);
        lab::fill(c.rng, nil, sizeof nil);
        lab::fill(c.rng, fresh, sizeof fresh);
        const uint32_t cnt = c.rng.below(7);
        for (uint32_t k = 0; k < 6; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::put32(nodes[k], 0xC, (uint32_t)pool[c.rng.below(8)]);
            for (int side = 0; side < 2; ++side) {
                const uint32_t pick = c.rng.below(3);
                void* child = (pick == 0 || k + 1 >= cnt) ? (void*)nil : (void*)nodes[k + 1 + c.rng.below(cnt - k - 1)];
                lab::putp(nodes[k], 4 + 4 * side, child);
            }
        }
        lab::putp(head, 4, cnt == 0 ? (void*)nil : (void*)nodes[0]);
        lab::putp(head, 8, nil);
        lab::put32(fresh, 0xC, (uint32_t)pool[c.rng.below(8)]);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(head, fresh); },
                  [&] { return h2::impl::FUN_005cc740(head, nullptr, fresh); });
    }
}
