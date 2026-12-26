// Differential test: ZShotActivate_RegisterMessages (0x004B7AD0, plain RET, no argument, no ECX input; globals 0x006A8C64 pointer + three word globals 0x006ADAB0/2/4) against the original code.
// 0x004206E0 (sites 0x004B7AE9 / 0x004B7B0E / 0x004B7B33, __thiscall on [sys+0x98], FOUR stack arguments, RET 0x10) is mocked: it logs ECX and the four arguments (three .data ADDRESSES, a
// constant 0 and the ids 0x44 / 0x45 / 0x46) and returns a random full EAX. The word globals are declared as one 6-byte region (randomised, compared). EAX = the third result in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZShotActivate_RegisterMessages.cpp"

LAB_TEST(0x004B7AD0, 111, ZShotActivate_RegisterMessages) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004B7AD0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004B7AE9, 0x004B7B0E, 0x004B7B33});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.global(0x006ADAB0, 6);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZShotActivate_RegisterMessages(); });
    }
}
