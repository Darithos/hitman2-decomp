// Differential test: FUN_005efc60 (0x005EFC60, __stdcall(a), RET 4): `a ? 0x004355C0(a) : [g_pSysInterface->[0x98] + 0xAD8]`.
//  * 0x004355C0 (CurrentRoom, __thiscall, no stack argument, plain RET) is mocked at its call site 0x005EFC7E (MockU32: logs ECX = a, returns a random full EAX).
//  * g_pSysInterface (reached through the .rdata cell 0x006643D8) is the ready-made fixture lab::SysIf: the null path reads [engine + 0xAD8].
// ECX / EDX are garbage on purpose (the function ignores them). a is null a third of the time. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005efc60.cpp"

LAB_TEST(0x005EFC60, 38, FUN_005efc60) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005EFC60;
    lab::CallMocks cm;
    cm.mock(0x004355C0, (void*)&lab::MockU32<0x004355C0>::fn);
    cm.sites({0x005EFC7E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t room[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(room, sizeof room);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, room, sizeof room);
        sys.fill(c.rng);
        void* const a = (c.rng.below(3) == 0) ? nullptr : (void*)room;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::FUN_005efc60((void*)0x11111111, (void*)0x22222222, a); });
    }
}
