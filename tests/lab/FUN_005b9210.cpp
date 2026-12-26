// Differential test: FUN_005b9210 (0x005B9210, __thiscall, one argument, RET 4) against the original code: the n-th node (0-based) of the singly linked list at this+0x24 (link at node+0x30),
// 0 when the list is shorter. Lists of 0..6 nodes; n = 0, 1.., beyond the end, and "negative" values (0xFFFFFFFF, 0x80000000: the loop runs until the list ends). EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b9210.cpp"

LAB_TEST(0x005B9210, 36, FUN_005b9210) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B9210;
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
        uint32_t n;
        switch (c.rng.below(8)) {
            case 0: n = 0xFFFFFFFFu; break;
            case 1: n = 0x80000000u; break;
            case 2: n = c.rng.u32(); break;
            default: n = c.rng.below(9); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005b9210(self, nullptr, n); });
    }
}
