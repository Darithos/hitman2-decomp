// Differential test: CHM2Slider_vf215 (0x00534630) against the original code. Lab v2: the direct call 0x00424330 is mocked (logs ECX = the helper object and the argument).
// Global fixture: 0x006A8C64 (g_pSysInterface) points at the lab::SysIf block; its +0x98 is the helper object.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CHM2Slider_vf215.cpp"

LAB_TEST(0x00534630, 22, CHM2Slider_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534630;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x00534640});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (i % 5 == 0) lab::put32(self, 0x20, (i & 8) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Slider_vf215(self, nullptr); });
    }
}
