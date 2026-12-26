// Differential test: FUN_005250d0 (0x005250D0, constructor, __thiscall, five stack arguments, RET 0x14) against the original code. The base constructor 0x00527EC0 (__thiscall, one stack argument,
// RET 4) is mocked: it logs ECX and the argument and touches no memory, so the four field stores and the vtable store of the original are what the post-state compares. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005250d0.cpp"

LAB_TEST(0x005250D0, 53, FUN_005250d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005250D0;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x005250D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3, a4); },
                  [&] { return h2::impl::FUN_005250d0(self, nullptr, a0, a1, a2, a3, a4); });
    }
}
