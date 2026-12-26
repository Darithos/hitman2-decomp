// Differential test: ZItem_vf180 (0x00474190) against the original code. Lab v2: the direct call 0x00424330 is mocked (it logs ECX = the helper object and the argument).
// Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf. The early path (this->0x64 == 0) is driven explicitly (a third of the cases).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf180.cpp"

LAB_TEST(0x00474190, 26, ZItem_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00474190;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x004741A4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) lab::put32(self, 0x64, 0);                 // the early-return path (EAX = 0)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItem_vf180(self, nullptr); });
    }
}
