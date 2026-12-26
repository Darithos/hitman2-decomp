// Differential test: CSoundMenu_OnKeyDown (0x005506E0) against the original code. Both callees are mocked: 0x00550200 (__thiscall, no stack argument, logs ECX) and 0x0054C6C0
// (__thiscall, RET 4, logs ECX and the key; returns a random full EAX). The key is driven to 0x105 about half the time, to 0x104/0x106 (neighbours of the compare) and to random values.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CSoundMenu_OnKeyDown.cpp"

LAB_TEST(0x005506E0, 34, CSoundMenu_OnKeyDown) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005506E0;
    lab::CallMocks cm;
    cm.mock(0x00550200, (void*)&lab::MockU32<0x00550200>::fn);
    cm.mock(0x0054C6C0, (void*)&lab::MockU32<0x0054C6C0, uint32_t>::fn);
    cm.sites({0x005506F0, 0x005506F8});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CSoundMenu_OnKeyDown(self, nullptr, key); });
    }
}
