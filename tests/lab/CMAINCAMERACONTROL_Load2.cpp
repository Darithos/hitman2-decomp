// Differential test: CMAINCAMERACONTROL_Load2 (0x004C6880) against the original code. __thiscall, no stack argument, plain RET via the tail jump to 0x004C6FF0 (mocked, E9 site 0x004C68CF);
// EAX = that mock's result. 0x00424330 returns the geometry block, 0x00424310 (both thiscall, RET 4) a random ref; slot 70 of the geometry block's vtable (3 stack arguments, RET 12) logs
// ECX, the word, ref2 and the leading 0. Global: g_pSysInterface (pointer fixture, the helper object at +0x98).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMAINCAMERACONTROL_Load2.cpp"

LAB_TEST(0x004C6880, 84, CMAINCAMERACONTROL_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C6880;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004C6FF0, (void*)&lab::MockU32<0x004C6FF0>::fn);
    cm.sites({0x004C6898, 0x004C68B2, 0x004C68CF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT gvt;
    gvt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(geom);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::putp(geom, 0, gvt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMAINCAMERACONTROL_Load2(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
