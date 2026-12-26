// Differential test: FUN_0042ce60 (0x0042CE60, __thiscall, seven stack arguments, RET 0x1C) against the original code. No calls. Globals: 0x006A8C70 (last node of a linked list, a POINTER:
// null = empty list, else a mock node; written as `this`) and 0x006A8C6C (first node, written only on the empty-list path). The node's word at +0x1D is random so the +1 wraps at 0xFFFF
// in some cases; the node's +0x14 link is the observable store. EAX = this in full.
#include "lab.h"
#include "../../src/engine/FUN_0042ce60.cpp"

LAB_TEST(0x0042CE60, 126, FUN_0042ce60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042CE60;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t node[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.global(0x006A8C6C, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(4) == 0) { const uint16_t w = 0xFFFF; memcpy(node + 0x1D, &w, 2); }
        sc.globalPtr(0x006A8C70, c.rng.below(3) == 0 ? nullptr : (void*)node, 0);
        uint32_t a[7];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); },
                  [&] { return h2::impl::FUN_0042ce60(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6]); });
    }
}
