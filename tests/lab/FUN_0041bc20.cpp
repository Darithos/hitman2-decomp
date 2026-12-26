// Differential test: FUN_0041bc20 (0x0041BC20, __thiscall, prev + node, RET 8) against the original code. Doubly linked list head at this+0xA04, nodes of 0x20 bytes (+0xC prev, +0x10 next).
// Eight nodes: a random acyclic chain of 0..7 of them forms the list; `prev` is null, a chain node, a node outside the chain, or the new node itself (alias: the original re-reads
// [node+0x10] after its stores); the new node is any of the eight. No calls, no globals. EAX (the old tail or the node) compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0041bc20.cpp"

LAB_TEST(0x0041BC20, 133, FUN_0041bc20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0041BC20;
    alignas(16) uint8_t self[0xA10];
    alignas(16) uint8_t nodes[8][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        for (auto& n : nodes) {                                   // stray links: null or another node (never garbage: the original dereferences them)
            lab::putp(n, 0x0C, c.rng.below(3) ? nullptr : nodes[c.rng.below(8)]);
            lab::putp(n, 0x10, c.rng.below(3) ? nullptr : nodes[c.rng.below(8)]);
        }
        const uint32_t len = c.rng.below(8);                      // chain length 0..7
        uint32_t order[8] = {0, 1, 2, 3, 4, 5, 6, 7};
        for (uint32_t k = 7; k > 0; --k) { const uint32_t j = c.rng.below(k + 1); const uint32_t t = order[k]; order[k] = order[j]; order[j] = t; }
        for (uint32_t k = 0; k < len; ++k) {
            lab::putp(nodes[order[k]], 0x0C, k ? nodes[order[k - 1]] : nullptr);
            lab::putp(nodes[order[k]], 0x10, k + 1 < len ? nodes[order[k + 1]] : nullptr);
        }
        lab::putp(self, 0xA04, len ? nodes[order[0]] : nullptr);
        void* node = nodes[c.rng.below(8)];
        void* prev = nullptr;
        switch (c.rng.below(5)) {
            case 0: case 1: prev = nullptr; break;
            case 2: if (len) prev = nodes[order[c.rng.below(len)]]; break;
            case 3: prev = nodes[c.rng.below(8)]; break;
            default: prev = node; break;
        }
        // the append case needs a prev == nullptr more often, and prev with a null link (chain head / a node whose +0xC is 0) is covered by case 2
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, prev, node); }, [&] { return h2::impl::FUN_0041bc20(self, nullptr, prev, node); });
    }
}
