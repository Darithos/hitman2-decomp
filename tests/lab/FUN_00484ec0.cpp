// Differential test: FUN_00484ec0 (0x00484EC0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object (tests/lab/sysif.h).
// Direct callees mocked: 0x00424310 (__thiscall, one stack argument: RET 4 through its `jmp 0x004283E0`, whose target ends `ret 4`; ECX = the engine object, argument = [this+8]) and
// 0x0042BDC0 (__thiscall, RET 4: ECX = the stream argument, argument = the result of the first call; its real code ends `mov eax,esi` = a full EAX, the mock returns a random full EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00484ec0.cpp"

LAB_TEST(0x00484EC0, 34, FUN_00484ec0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00484EC0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00484ED0, 0x00484EDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = (void*)(uintptr_t)c.rng.u32();            // only passed on (the callees are mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00484ec0(self, nullptr, stream); });
    }
}
