// Differential test: ZHITMAN2_ForceLookAroundMode (0x005207A0) against the original code. The dword at +0x11F0 is driven to exactly 1 (about a third of the cases), 0, 3 and random, so both
// branches of the byte store at +0x11E1 run. The direct call 0x00520840 (__thiscall, ONE stack argument = 3, RET 4; it always writes all of EAX) is mocked (logs ECX and the argument, returns a
// scripted full EAX). The three byte stores are compared as memory; EAX is the mock's value.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_ForceLookAroundMode.cpp"

LAB_TEST(0x005207A0, 58, ZHITMAN2_ForceLookAroundMode) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005207A0;
    lab::CallMocks cm;
    cm.mock(0x00520840, (void*)&lab::MockU32<0x00520840, uint32_t>::fn);
    cm.sites({0x005207C6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: case 1: lab::put32(self, 0x11F0, 1); break;
            case 2: lab::put32(self, 0x11F0, c.rng.below(2) ? 0u : 3u); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_ForceLookAroundMode(self, nullptr); });
    }
}
