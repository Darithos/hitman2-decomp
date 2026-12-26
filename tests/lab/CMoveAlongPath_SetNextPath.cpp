// Differential test: CMoveAlongPath_SetNextPath (0x005973C0, RET 8) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object
// (sysif.h). Direct callee mocked at the call site 0x005973D7: 0x00424330 (__thiscall, ECX = the engine object, one argument = pathId, RET 4; MockU32: random full EAX, which must be returned and
// stored at this+0x53; startArg is stored at this+0x45, both at odd offsets inside a random block). pathId == 0 skips everything (EAX = 0, no write).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CMoveAlongPath_SetNextPath.cpp"

LAB_TEST(0x005973C0, 42, CMoveAlongPath_SetNextPath) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005973C0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x005973D7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        uint32_t id = c.rng.u32();
        if ((i & 3) == 0) id = 0;                         // the null-id path: EAX = 0, nothing else happens
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, a2); }, [&] { return h2::impl::CMoveAlongPath_SetNextPath(self, nullptr, id, a2); });
    }
}
