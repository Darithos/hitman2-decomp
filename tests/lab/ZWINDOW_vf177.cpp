// Differential test: ZWINDOW_vf177 (0x004C3F70) against the original code. Lab v2: the direct call 0x00424330 (GeomRefToPtr) is mocked (it logs ECX = the helper
// object and the argument, returns a scripted full EAX); global fixture: 0x006A8C64 (g_pSysInterface) points at a mock block whose +0x98 holds the helper object.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOW_vf177.cpp"

LAB_TEST(0x004C3F70, 22, ZWINDOW_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C3F70;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x004C3F80});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (i % 7 == 0) lab::put32(self, 0x60, 0);                    // the zero reference
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOW_vf177(self, nullptr); });
    }
}
