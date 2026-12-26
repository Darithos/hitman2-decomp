// Differential test: ZROOM_SetAttachedDrawBaseGeom (0x0044E4B0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via the standard sysif block (+0x98 = the engine object,
// the receiver of the call). The callee 0x00424300 (__thiscall, one stack argument, RET 4 through its tail jump) is mocked at 0x0044E4C4: the log records ECX (= the engine object) and the
// argument; its random result is stored (unaligned) at this+0xB3 and returned: the post-state of the object and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZROOM_SetAttachedDrawBaseGeom.cpp"

LAB_TEST(0x0044E4B0, 35, ZROOM_SetAttachedDrawBaseGeom) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044E4B0;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.sites({0x0044E4C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZROOM_SetAttachedDrawBaseGeom(self, nullptr, ref); });
    }
}
