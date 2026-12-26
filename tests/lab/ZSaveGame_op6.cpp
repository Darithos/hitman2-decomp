// Differential test: ZSaveGame_op6 (0x0042C0B0) against the original code. Direct calls mocked: 0x00424310 (GeomPtrToRef on the helper object, result passed on) and 0x0042BDC0
// (the stream write). Global fixture: 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h; the helper object is the one stored at sysif+0x98.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZSaveGame_op6.cpp"

LAB_TEST(0x0042C0B0, 39, ZSaveGame_op6) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042C0B0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0042C0C4, 0x0042C0CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZSaveGame_op6(self, nullptr, arg); });
    }
}
