// Differential test: FUN_004a0e00 (0x004A0E00) against the original code. __thiscall, one stack argument (RET 4). Appends a node to the doubly linked list in `this` (+8 count, +0x14 tail,
// +0x18 head) and returns the EAX of 0x004A0DD0, mocked at 0x004A0E2E (__thiscall, no stack argument, plain RET, writes all of EAX on every path; logs ECX). Driven: count 0 / non-zero (head
// store), tail null / a separate block / this / the node itself, and the aliasing cases node == this and node == this+4 (where the second read of this+0x14 sees the store to node+0x10 and
// the `inc` re-reads this+8 after the stores). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a0e00.cpp"

LAB_TEST(0x004A0E00, 54, FUN_004a0e00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A0E00;
    lab::CallMocks cm;
    cm.mock(0x004A0DD0, (void*)&lab::MockU32<0x004A0DD0>::fn);
    cm.sites({0x004A0E2E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t node[0x40];
    alignas(16) uint8_t tail[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(tail, sizeof tail);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, tail, sizeof tail);
        void* n = node;
        switch (c.rng.below(8)) {
            case 0: n = self; break;
            case 1: n = self + 4; break;
            default: break;
        }
        const uint32_t cnt = (c.rng.below(3) == 0) ? 0u : (c.rng.below(5) == 0 ? 0xFFFFFFFFu : c.rng.below(100));
        lab::put32(self, 8, cnt);
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0x14, 0); break;
            case 1: lab::putp(self, 0x14, self); break;
            case 2: lab::putp(self, 0x14, n); break;
            default: lab::putp(self, 0x14, tail); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_004a0e00(self, nullptr, n); });
    }
}
