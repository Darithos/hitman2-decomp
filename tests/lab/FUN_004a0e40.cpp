// Differential test: FUN_004a0e40 (0x004A0E40, __thiscall, one argument, RET 4) against the original code: linked-list unlink. Four separate blocks (list object, node, prev, next) are
// compared. node+0x0C (prev) and node+0x10 (next) are null or point at the blocks; list+0x18 is the node half of the time. 0x004A0DD0 (__thiscall, ECX = list, no stack argument,
// plain RET, writes EAX on every path) is mocked and its random result is the EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a0e40.cpp"

LAB_TEST(0x004A0E40, 72, FUN_004a0e40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A0E40;
    lab::CallMocks cm;
    cm.mock(0x004A0DD0, (void*)&lab::MockU32<0x004A0DD0>::fn);
    cm.sites({0x004A0E80});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], node[0x20], prev[0x20], next[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(prev, sizeof prev);
    sc.add(next, sizeof next);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, prev, sizeof prev);
        lab::fill(c.rng, next, sizeof next);
        lab::putp(node, 0x0C, c.rng.coin() ? (void*)prev : nullptr);
        lab::putp(node, 0x10, c.rng.coin() ? (void*)next : nullptr);
        if (c.rng.coin()) lab::putp(self, 0x18, node);
        if (c.rng.below(3) == 0) lab::putp(self, 0x14, nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_004a0e40(self, nullptr, node); });
    }
}
