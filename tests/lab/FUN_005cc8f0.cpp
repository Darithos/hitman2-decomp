// Differential test: FUN_005cc8f0 (0x005CC8F0) against the original code. __thiscall, one stack argument (a node or 0 = the root at this+4), RET 4; two virtual calls through [this] (slot 7, one stack
// argument, RET 4, mock returns small signed values so that the signed max compare hits ties, both orders and negative counters). Sentinel = the dword at this+8: the node's children are
// driven equal to it / different. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005cc8f0.cpp"

namespace {
uint32_t __fastcall t05cc8f0_M7(void* self, void*, uint32_t a) {
    lab::rec(7, self, a);
    return (uint32_t)((int32_t)(lab::ret32() % 9u) - 3);
}
}

LAB_TEST(0x005CC8F0, 77, FUN_005cc8f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CC8F0;
    lab::MockVT vt;
    vt.set(7, (void*)&t05cc8f0_M7);        // vtable 0x0065F6F4 slot 7 (displacement 0x1C): the receiver is this
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodeA[0x20];
    alignas(16) uint8_t nodeB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodeA, sizeof nodeA);
    sc.add(nodeB, sizeof nodeB);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodeA, sizeof nodeA);
        lab::fill(c.rng, nodeB, sizeof nodeB);
        lab::putp(self, 0, vt.slot);
        const uint32_t nil = c.rng.u32() | 0x1000u;
        lab::put32(self, 8, nil);
        lab::putp(self, 4, nodeB);                                         // the root used when the argument is 0
        const uint32_t m = c.rng.below(4);
        lab::put32(nodeA, 4, (m & 1) ? nil : c.rng.u32());
        lab::put32(nodeA, 8, (m & 2) ? nil : c.rng.u32());
        lab::put32(nodeB, 4, c.rng.below(2) ? nil : c.rng.u32());
        lab::put32(nodeB, 8, c.rng.below(2) ? nil : c.rng.u32());
        void* const node = c.rng.below(3) == 0 ? nullptr : (void*)nodeA;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005cc8f0(self, nullptr, node); });
    }
}
