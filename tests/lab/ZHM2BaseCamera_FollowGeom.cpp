// Differential test: ZHM2BaseCamera_FollowGeom (0x004EA330). g_pSysInterface (0x006A8C64) is a pointer fixture (engine object at sys+0x98); this+0x86 points at a mock block (null in a third of
// the cases: EAX = 0). 0x00424330 (thiscall, one stack argument, RET 4 through its tail jump) is mocked at the call site 0x004EA34B and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2BaseCamera_FollowGeom.cpp"

LAB_TEST(0x004EA330, 33, ZHM2BaseCamera_FollowGeom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EA330;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004EA34B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(self, 0x86, 0);
        else lab::putp(self, 0x86, geom);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2BaseCamera_FollowGeom(self, nullptr); });
    }
}
