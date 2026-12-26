// Differential test: FUN_005590a0 (0x005590A0, RET 12): three calls of the mocked 0x00424330 (__thiscall, 1 stack arg, full EAX; sites 0x005590B4 / 0x005590CF / 0x005590EB) on the engine object of
// the g_pSysInterface fixture (lab::SysIf); the results land in this+0xFA / +0xFE / +0x102 and the last one is EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005590a0.cpp"

LAB_TEST(0x005590A0, 90, FUN_005590a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005590A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x005590B4, 0x005590CF, 0x005590EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::FUN_005590a0(self, nullptr, a, b, cc); });
    }
}
