// Differential test: FUN_005e5fd0 (0x005E5FD0) against the original code (__thiscall, one argument `node`, RET 4): free a linked tree.
//   if (!node) return <entry EAX> ;
//   do { this.0x005E5FD0(n->9) ; next = n->5 ; 0x005D6260(n + 0xD) ; r = 0x005C93B0(n, 0x1D) ; n = next ; } while (next) ; return r ;
// Mocks (direct call sites): the recursive call 0x005E5FE6 (__thiscall, one argument, RET 4), 0x005D6260 (__thiscall, no argument, plain RET: logs ECX) and 0x005C93B0 (__stdcall, RET 8,
// ECX is not read by the callee: a __stdcall mock logging both arguments; its random result is the function's EAX). The node chain has 0..3 nodes of 0x20 bytes with random child
// pointers (never followed: the recursive call is mocked and logs the child). The original is entered with a chosen EAX (lab::EaxThunk) that must come back on the null path.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e5fd0.cpp"

namespace {
uint32_t __stdcall M5C93B0(uint32_t a, uint32_t b) {
    lab::rec(0x005C93B0, nullptr, a, b);
    return lab::ret32();
}
}

LAB_TEST(0x005E5FD0, 60, FUN_005e5fd0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005E5FD0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005E5FD0, (void*)&lab::MockU32<0x005E5FD0, uint32_t>::fn);
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);
    cm.mock(0x005C93B0, (void*)&M5C93B0);
    cm.sites({0x005E5FE6, 0x005E5FF1, 0x005E5FFB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], n0[0x20], n1[0x20], n2[0x20];
    uint8_t* const nodes[3] = {n0, n1, n2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (uint8_t* n : nodes) sc.add(n, 0x20);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint8_t* n : nodes) lab::fill(c.rng, n, 0x20);
        const int len = (int)c.rng.below(4);                          // 0 = null node, 1..3 = chain length
        for (int k = 0; k < len; ++k) lab::putp(nodes[k], 5, k + 1 < len ? nodes[k + 1] : nullptr);
        void* const node = len == 0 ? nullptr : (void*)n0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005e5fd0(self, k, node); });
    }
}
