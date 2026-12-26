// Differential test: FUN_005e2bb0 (0x005E2BB0, __thiscall (this, node), RET 4): a loop over a chain of nodes (next pointer at node+5, subtree at node+9, embedded vector at node+0xD). Every callee is mocked at
// its call site: the recursion 0x005E2BB0 (one stack argument; it logs the subtree field and sometimes truncates the chain by zeroing the CURRENT node's next field, which the original reads AFTER
// the call), 0x005D6260 (thiscall, no argument), 0x005C93B0 (thiscall-looking, two stack arguments, RET 8; logs ECX = this and both arguments). EAX = the last 0x005C93B0 result, or the CALLER's EAX
// for a null node (lab::EaxThunk + entryEax), compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e2bb0.cpp"

namespace {
uint8_t* g_nodes = nullptr;               // pool of 4 nodes of 0x30 bytes
uint32_t __fastcall M2BB0(void* self, void*, uint32_t sub) {
    lab::rec(0x005E2BB0, self, sub);
    const uint32_t r = lab::ret32();
    // `sub` holds the address of the node being processed (the test stores it at node+9): zero its next field now and then
    if (sub >= (uint32_t)(uintptr_t)g_nodes && sub < (uint32_t)(uintptr_t)g_nodes + 4 * 0x30 && (r & 3) == 0) lab::put32((void*)(uintptr_t)sub, 5, 0);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E2BB0, 60, FUN_005e2bb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005E2BB0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005E2BB0, (void*)&M2BB0);
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);
    cm.mock(0x005C93B0, (void*)&lab::MockU32<0x005C93B0, uint32_t, uint32_t>::fn);
    cm.sites({0x005E2BC6, 0x005E2BD1, 0x005E2BDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t nodes[4 * 0x30];
    g_nodes = nodes;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        // chain of 1..4 nodes: node k -> node k+1 (next at +5), the last one -> 0; +9 holds the node's own address
        const unsigned len = 1 + c.rng.below(4);
        for (unsigned k = 0; k < 4; ++k) {
            uint8_t* n = nodes + k * 0x30;
            lab::put32(n, 5, (k + 1 < len) ? (uint32_t)(uintptr_t)(n + 0x30) : 0u);
            lab::put32(n, 9, (uint32_t)(uintptr_t)n);
        }
        const uint32_t node = (c.rng.below(6) == 0) ? 0u : (uint32_t)(uintptr_t)nodes;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005e2bb0(self, k, node); });
    }
}
