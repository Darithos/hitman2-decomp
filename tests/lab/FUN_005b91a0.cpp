// Differential test: FUN_005b91a0 (0x005B91A0, __thiscall, no argument, plain RET) against the original code: the number of nodes of the singly linked list at this+0x24 (link at node+0x30).
// Lists of 0..6 nodes are driven (an empty list dereferences nothing). EAX = the count in all 32 bits.
#include "lab.h"
#include "../../src/engine/FUN_005b91a0.cpp"

LAB_TEST(0x005B91A0, 25, FUN_005b91a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B91A0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[6][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int len = (int)c.rng.below(7);
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::putp(nodes[k], 0x30, (k + 1 < len) ? (const void*)nodes[k + 1] : nullptr);
        }
        lab::putp(self, 0x24, len ? (const void*)nodes[0] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b91a0(self, nullptr); });
    }
}
