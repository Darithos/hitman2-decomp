// Differential test: FUN_0041bb10 (0x0041BB10, __thiscall, 2 stack args, RET 8) against the original. Record array (stride 20 at this+4, count this+0xA0C, capacity this+0xA08) in one block;
// list nodes (+4 signed key, +8 flag/pointer, +0x10 next) are separate blocks chained randomly. The call 0x0041BC20 (__thiscall, RET 8) is mocked. Counts below / at / above the capacity.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041bb10.cpp"

LAB_TEST(0x0041BB10, 107, FUN_0041bb10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0041BB10;
    lab::CallMocks cm;
    cm.mock(0x0041BC20, (void*)&lab::MockU32<0x0041BC20, uint32_t, uint32_t>::fn);
    cm.sites({0x0041BB6A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA20];
    alignas(16) uint8_t nodes[5][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t cap = c.rng.below(10);
        const uint32_t cnt = c.rng.below(4) == 0 ? cap : c.rng.below(10);
        lab::put32(self, 0xA08, cap);
        lab::put32(self, 0xA0C, cnt);
        for (uint32_t k = 0; k < 5; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::put32(nodes[k], 4, c.rng.below(8) - 4u);
            lab::put32(nodes[k], 8, c.rng.below(4) == 0 ? c.rng.u32() | 1u : 0u);
            const uint32_t nx = k + 1 + c.rng.below(3);   // forward links only: no cycles
            lab::put32(nodes[k], 0x10, nx < 5 ? (uint32_t)(uintptr_t)nodes[nx] : 0u);
        }
        lab::put32(self, 0xA04, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[c.rng.below(5)]);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(8) - 4u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0041bb10(self, nullptr, a1, a2); });
    }
}
