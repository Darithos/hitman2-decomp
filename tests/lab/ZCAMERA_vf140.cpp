// Differential test: ZCAMERA_vf140 (0x00435590) against the original code. Lab v2: the direct call 0x00424330 is mocked (MockZ: zero about half of the time, so the
// fall-through path that re-reads the global runs); global fixture: 0x006A8C64 (SysIf), engine object at +0x98 with the value at +0xAD8 randomised.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf140.cpp"

LAB_TEST(0x00435590, 47, ZCAMERA_vf140) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00435590;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.sites({0x004355A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (i % 4 == 0) lab::put32(self, 0x1C, 0u);                    // this->0x1C == 0: no call, direct read of 0xAD8
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCAMERA_vf140(self, nullptr); });
    }
}
