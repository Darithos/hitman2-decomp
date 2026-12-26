// Differential test: ZItemTemplateAmmo_vf198_GetProjectileTemplate (0x004787F0) against the original code. Lab v2: the direct call 0x00424330 is mocked.
// The original is `void`, but its EAX at the RET is the callee's result: the test compares the full EAX. Global fixture: g_pSysInterface via lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf198_GetProjectileTemplate.cpp"

LAB_TEST(0x004787F0, 25, ZItemTemplateAmmo_vf198_GetProjectileTemplate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004787F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00478803});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemTemplateAmmo_vf198_GetProjectileTemplate(self, nullptr); });
    }
}
