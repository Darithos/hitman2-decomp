// Differential test: ZAllocMany_vf191 (0x0042C760) against the original code. Lab v2: the direct call 0x00424330 is mocked (MockZ: zero about half of the time,
// so both store branches run); global fixture: 0x006A8C64 (g_pSysInterface, the SysIf fixture) with the engine object at +0x98.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf191.cpp"

LAB_TEST(0x0042C760, 39, ZAllocMany_vf191) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042C760;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);     // __thiscall, 1 stack arg, full EAX (zero about half of the time)
    cm.sites({0x0042C773});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZAllocMany_vf191(self, nullptr, arg); });
    }
}
