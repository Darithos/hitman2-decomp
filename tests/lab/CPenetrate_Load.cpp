// Differential test: CPenetrate_Load (0x004D7050) against the original code. __thiscall, one ignored stack argument (RET 4). Virtual slot 9 (stored vtable 0x00653690, no stack argument; mock
// returns a random value that must be passed on as the argument of the direct call) and the direct call 0x004D6FA0 (mocked at 0x004D7064: __thiscall, one stack argument, RET 4, random
// full EAX). Bit 6 of [this+8] is cleared before the virtual call. EAX = (the callee's EAX & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CPenetrate_Load.cpp"

LAB_TEST(0x004D7050, 31, CPenetrate_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D7050;
    lab::CallMocks cm;
    cm.mock(0x004D6FA0, (void*)&lab::MockU32<0x004D6FA0, uint32_t>::fn);
    cm.sites({0x004D7064});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (i & 1) lab::put32(self, 8, (c.rng.u32() & 1) ? 0xFFFFFFFFu : 0x40u);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CPenetrate_Load(self, nullptr, a1); });
    }
}
