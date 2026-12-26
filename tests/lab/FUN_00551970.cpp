// Differential test: FUN_00551970 (0x00551970) against the original code. Both callees are mocked: 0x00551580 (__thiscall, no stack argument, logs ECX) and 0x0054C6C0
// (__thiscall, RET 4, logs ECX and the key; returns a random full EAX). The key is driven to 0x105 about half the time, to 0x104/0x106 (neighbours of the compare) and to random values.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00551970.cpp"

LAB_TEST(0x00551970, 34, FUN_00551970) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00551970;
    lab::CallMocks cm;
    cm.mock(0x00551580, (void*)&lab::MockU32<0x00551580>::fn);
    cm.mock(0x0054C6C0, (void*)&lab::MockU32<0x0054C6C0, uint32_t>::fn);
    cm.sites({0x00551980, 0x00551988});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t key = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: key = 0x105u; break;
            case 1: key = 0x104u + 2u * c.rng.below(2); break;
            case 2: key = 0x105u ^ (1u << c.rng.below(32)); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_00551970(self, nullptr, key); });
    }
}
