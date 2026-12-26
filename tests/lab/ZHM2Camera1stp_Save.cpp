// Differential test: ZHM2Camera1stp_Save (0x004ECD10) against the original code. __thiscall(this, s), RET 4, EAX = (EAX of the last operator<< call & ~0xFF) | 1.
// All ten direct calls are mocked (random full-EAX results, so the returned value is compared in full): 0x004EAB30 (RET 4), 0x0042BDC0 x6 (ECX = stream, 1 value arg, RET 4), 0x0042BE80 (pointer arg),
// 0x00424310 (ECX = [g_pSysInterface+0x98], 1 arg), 0x0042BE00 (byte arg widened). Global g_pSysInterface 0x006A8C64 is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZHM2Camera1stp_Save.cpp"

LAB_TEST(0x004ECD10, 152, ZHM2Camera1stp_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004ECD10;
    lab::CallMocks cm;
    cm.mock(0x004EAB30, (void*)&lab::MockU32<0x004EAB30, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, void*>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004ECD19, 0x004ECD27, 0x004ECD35, 0x004ECD43, 0x004ECD51, 0x004ECD5F, 0x004ECD76, 0x004ECD7E, 0x004ECD8E, 0x004ECD9C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2Camera1stp_Save(self, nullptr, stream); });
    }
}
