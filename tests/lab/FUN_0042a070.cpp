// Differential test: FUN_0042a070 (0x0042A070, __thiscall(node, x), RET 8) against the original code. Linked list of 16-byte nodes (three payload dwords + next at +0xC) in one block;
// the helper 0x0042A0C0 (__stdcall, RET 12: address, value, x) is mocked with random full-EAX results and logs its arguments. The null-node path never writes EAX: the original is entered
// through lab::EaxThunk with a random entry EAX and the reimplementation gets the same value as `entryEax`; all 32 bits of EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0042a070.cpp"

namespace {
uint32_t __stdcall T2a070Helper(uint32_t addr, uint32_t val, uint32_t x) {
    lab::rec(0x0042A0C0, nullptr, addr, val, x);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042A070, 74, FUN_0042a070) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    lab::EaxThunk th(0x0042A070);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0042A0C0, (void*)&T2a070Helper);
    cm.sites({0x0042A088, 0x0042A098, 0x0042A0A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t nodes[16 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        const uint32_t len = c.rng.below(7);                       // 0 = null list
        for (uint32_t n = 0; n < 7; ++n) lab::put32(nodes + 16 * n, 12, (n + 1 < len) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(nodes + 16 * (n + 1))) : 0u);
        void* head = len ? static_cast<void*>(nodes) : nullptr;
        const uint32_t x = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, head, x); }, [&] { return h2::impl::FUN_0042a070(self, k, head, x); });
    }
}
