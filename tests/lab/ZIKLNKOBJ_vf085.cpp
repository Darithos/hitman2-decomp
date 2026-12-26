// Differential test: ZIKLNKOBJ_vf085 (0x00471660) against the original code. vcall slot 253 (0x3F4, logged), then a tail jump to 0x0047F300 (mocked: logs ECX, scripted
// full EAX). Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf085.cpp"

LAB_TEST(0x00471660, 19, ZIKLNKOBJ_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00471660;
    lab::MockVT vt;
    vt.set(253, (void*)&lab::MockU32<253>::fn);
    lab::CallMocks cm;
    cm.mock(0x0047F300, (void*)&lab::MockU32<0x0047F300>::fn);
    cm.sites({0x0047166E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf085(self, nullptr); });
    }
}
