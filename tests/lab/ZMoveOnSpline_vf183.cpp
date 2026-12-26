// Differential test: ZMoveOnSpline_vf183 (0x00592CE0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, ECX of the direct call).
// Direct call 0x00424330 (__thiscall, 1 stack arg) is mocked (logs ECX and a2, returns a full random value = the second argument of vf184). `this` has a mock vtable with slot 184 (2 stack
// args: a1, r; full random EAX = the original's EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf183.cpp"

LAB_TEST(0x00592CE0, 45, ZMoveOnSpline_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);          // RET 8
    const Fn original = (Fn)0x00592CE0;
    alignas(16) uint8_t self[0x40];
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00592CF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(184, (void*)&lab::MockU32<184, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZMoveOnSpline_vf183(self, nullptr, a1, a2); });
    }
}
