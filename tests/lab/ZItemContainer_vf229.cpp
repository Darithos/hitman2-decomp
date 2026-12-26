// Differential test: ZItemContainer_vf229 (0x00479AF0) against the original code. Lab v2: the direct call 0x00424330 is mocked (it logs ECX = the helper object and the argument).
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf. The function pops one argument it never reads (RET 4): the test passes a random one.
// Cases: this->0x10C == 0 (EAX = 0), and the callee returning 0 or non-zero (the non-zero result is the EAX returned).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf229.cpp"

LAB_TEST(0x00479AF0, 36, ZItemContainer_vf229) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00479AF0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00479B06});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(self, 0x10C, 0);                // the early path (EAX = 0, no call)
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZItemContainer_vf229(self, nullptr, a1); });
    }
}
