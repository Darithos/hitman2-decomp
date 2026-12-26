// Differential test: FUN_00480420 (0x00480420) against the original code (__thiscall, plain RET). The direct call 0x00424330 (__thiscall, 1 stack argument, RET 4 through its tail
// target 0x00428470) is mocked: it logs ECX (the helper object at g_pSysInterface+0x98) and the argument ([this+0x51]) and returns a random full EAX. The flag byte +0x55 is 0 one time
// in three (the `xor eax,eax` path). Global fixture: 0x006A8C64 (tests/lab/sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00480420.cpp"

LAB_TEST(0x00480420, 32, FUN_00480420) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00480420;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x0048043A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(3) == 0) self[0x55] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00480420(self, nullptr); });
    }
}
