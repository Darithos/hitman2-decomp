// Differential test: FUN_0041b1e0 (0x0041B1E0) against the original code: push `node` on the list [this+0x2C] (node link at +4), EAX = node. The node is a separate block, or
//   (a quarter of the cases) ALIASES the object (node = this+0x28, so [node+4] is [this+0x2C]): the two stores must keep the original's order.
#include "lab.h"
#include "../../src/engine/FUN_0041b1e0.cpp"

LAB_TEST(0x0041B1E0, 16, FUN_0041b1e0) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041B1E0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t node[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        void* const n = (c.rng.below(4) == 0) ? (void*)(self + 0x28) : (void*)node;
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, n); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0041b1e0(self, nullptr, n); });
    }
}
