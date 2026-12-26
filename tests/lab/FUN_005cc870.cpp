// Differential test: FUN_005cc870 (0x005CC870) against the original code (__thiscall, one stack argument, RET 4): leftmost node of a subtree: follow [node+4] until it equals the sentinel [this+8].
// Nodes form an acyclic chain structure (the left link goes to a higher-numbered node or the sentinel, mostly the next one so chains are long); the start node is any node or the sentinel itself
// (whose left link is the sentinel: immediate return). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005cc870.cpp"

LAB_TEST(0x005CC870, 28, FUN_005cc870) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005CC870;
    alignas(16) uint8_t self[0x20], nodes[10][0x20];       // nodes[9] = the sentinel
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    auto P = [&](int i) { return (uint32_t)(uintptr_t)nodes[i]; };
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        for (int n = 0; n < 9; ++n) {
            const uint32_t r = c.rng.below(8);
            lab::put32(nodes[n], 4, (n == 8 || r == 0) ? P(9) : (r < 6 ? P(n + 1) : P(n + 1 + (int)c.rng.below(8 - n))));
        }
        lab::put32(nodes[9], 4, P(9));
        lab::put32(self, 8, P(9));
        const uint32_t node = P(c.rng.below(10));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005cc870(self, nullptr, node); });
    }
}
