// Differential test: ZMoveOnSpline_vf175 (0x00592A40) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, passed as ECX). The object at
// this+0x5C has a mock vtable (slot 7, no stack args, full random result = the argument of the direct call). Direct call 0x00424310 (__thiscall, 1 stack arg, full-EAX result) is mocked: it
// logs ECX (= the helper object) and the argument; its result is the original's EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf175.cpp"

LAB_TEST(0x00592A40, 27, ZMoveOnSpline_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00592A40;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00592A55});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT objVt;
    objVt.set(7, (void*)&lab::MockU32<7>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, objVt.slot);
        lab::putp(self, 0x5C, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf175(self, nullptr); });
    }
}
