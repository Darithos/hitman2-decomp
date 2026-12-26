// Differential test: FUN_005b91e0 (0x005B91E0, __thiscall, one argument, RET 4) against the original code: the index of node a1 in the singly linked list at this+0x24 (link at node+0x30),
// or 0xFFFFFFFF. Lists of 0..6 nodes; a1 is a node of the list (any position), a node of the pool that is NOT in the list, null or a random value. EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b91e0.cpp"

LAB_TEST(0x005B91E0, 34, FUN_005b91e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B91E0;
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
            lab::putp(nodes[k], 0x30, (k + 1 < len) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(self, 0x24, len ? (const void*)nodes[0] : nullptr);
        void* a1;
        switch (c.rng.below(6)) {
            case 0: a1 = nullptr; break;
            case 1: a1 = (void*)(uintptr_t)c.rng.u32(); break;
            default: a1 = nodes[c.rng.below(6)]; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b91e0(self, nullptr, a1); });
    }
}
