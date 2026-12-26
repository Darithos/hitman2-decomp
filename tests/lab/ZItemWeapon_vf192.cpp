// Differential test: ZItemWeapon_vf192 (0x00476EF0) against the original code. Lab v2: the direct call 0x00424330 is mocked (it logs ECX = the helper object and the argument).
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf192.cpp"

LAB_TEST(0x00476EF0, 25, ZItemWeapon_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00476EF0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00476F03});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf192(self, nullptr); });
    }
}
