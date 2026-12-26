// Differential test: FUN_004c57e0 (0x004C57E0) against the original code. __thiscall, 3 stack arguments (parent, a2, a3), RET 0xC; EAX = this. The helper 0x004C5780 (thiscall, RET 4)
// is mocked (logs ECX and its argument). The parent block's tail field (+0x76) is 0 (the list-head path) or points at a node block (the append path); both are driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004c57e0.cpp"

LAB_TEST(0x004C57E0, 68, FUN_004c57e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C57E0;
    lab::CallMocks cm;
    cm.mock(0x004C5780, (void*)&lab::MockU32<0x004C5780, uint32_t>::fn);
    cm.sites({0x004C5819});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t parent[0x90];
    alignas(16) uint8_t node[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    sc.add(node, sizeof node);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        lab::fill(c.rng, node, sizeof node);
        if (i & 1) lab::put32(parent, 0x76, 0); else lab::putp(parent, 0x76, node);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, parent, a2, a3); },
                  [&] { return h2::impl::FUN_004c57e0(self, nullptr, parent, a2, a3); });
    }
}
