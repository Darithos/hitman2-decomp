// Differential test: FUN_00461990 (0x00461990, __thiscall, one stack argument, RET 4, global g_pSysInterface). Mocks: 0x00424330 (site 0x004619A4, __thiscall on sys+0x98, one arg, scripted zero /
// non-zero), 0x00461850 (site 0x004619AF, writes only AL: MockBool), 0x00461CA0 (site 0x004619BC, two args, RET 8). EAX (0 / 1) compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00461990.cpp"

LAB_TEST(0x00461990, 66, FUN_00461990) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00461990;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.mock(0x00461850, (void*)&lab::MockBool<0x00461850>::fn);
    cm.mock(0x00461CA0, (void*)&lab::MockU32<0x00461CA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004619A4, 0x004619AF, 0x004619BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::FUN_00461990(self, nullptr, ref); });
    }
}
