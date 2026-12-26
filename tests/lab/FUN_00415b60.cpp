// Differential test: FUN_00415b60 (0x00415B60) against the original code: `0x005B1AA0(this = 0x006A60F4, 0x006A6108, 0x2000)` and its result in EAX.
// 0x005B1AA0 is __thiscall with RET 8 (two stack arguments) and is mocked at its call site 0x00415B6F: the log shows ECX and both arguments, the result is a full random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00415b60.cpp"

LAB_TEST(0x00415B60, 21, FUN_00415b60) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00415B60;
    lab::CallMocks cm;
    cm.mock(0x005B1AA0, (void*)&lab::MockU32<0x005B1AA0, uint32_t, uint32_t>::fn);
    cm.sites({0x00415B6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00415b60(); });
    }
}
