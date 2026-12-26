// Differential test: ZItemWeapon_vf191 (0x00476EC0) against the original code. Lab v2: the direct call 0x00424310 is mocked (it logs ECX = the helper object and the argument).
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf. The result is stored at this->0x92 and returned (full EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf191.cpp"

LAB_TEST(0x00476EC0, 35, ZItemWeapon_vf191) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00476EC0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x00476ED4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZItemWeapon_vf191(self, nullptr, a1); });
    }
}
