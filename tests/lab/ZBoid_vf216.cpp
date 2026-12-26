// Differential test: ZBoid_vf216 (0x004F6430) against the original code. Lab v2: the direct call 0x00424330 is mocked (MockZ: zero about half of the time); global
// fixture: 0x006A8C64 (g_pSysInterface, the SysIf fixture). Drives: a3 == 0 and != 0, this->0x1DD == 0 and != 0 (inc / sub branches), every store.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf216.cpp"

LAB_TEST(0x004F6430, 131, ZBoid_vf216) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F6430;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.sites({0x004F6484});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.coin()) lab::put32(self, 0x1DD, 0u);                 // the `this->0x1DD == 0` branch (inc) half of the time
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        const uint32_t a3 = (i % 3 == 0) ? 0u : c.rng.u32();            // the `a3 == 0` branch a third of the time
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZBoid_vf216(self, nullptr, a1, a2, a3); });
    }
}
