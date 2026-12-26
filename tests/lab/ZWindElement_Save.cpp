// Differential test: ZWindElement_Save (0x004B13B0, __thiscall, one argument, RET 4) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h), whose +0x98 holds
// the engine object. GeomPtrToRef 0x00424310 (__thiscall, ECX = the engine object, ONE stack argument = [this+0x72], RET 4 on every path, writes all of EAX) and the stream operator<<(int)
// 0x0042BDC0 (ECX = the stream, ONE stack argument = the previous result, RET 4, returns the stream in all of EAX) are mocked with MockU32 (they log ECX and the argument). The flag dword at
// this+8 is random (bit 6 cleared, the rest kept). EAX = (stream-call result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZWindElement_Save.cpp"

LAB_TEST(0x004B13B0, 40, ZWindElement_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B13B0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004B13C4, 0x004B13CE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWindElement_Save(self, nullptr, stream); });
    }
}
