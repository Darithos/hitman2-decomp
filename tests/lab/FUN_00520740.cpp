// Differential test: FUN_00520740 (0x00520740) against the original code. The direct call 0x00520840 (__thiscall, ONE stack argument = 1, RET 4; it always writes all of EAX) is mocked (logs ECX and
// the argument, returns a scripted full EAX); the byte store at +0x11EF after the call is compared as memory. EAX is the mock's value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00520740.cpp"

LAB_TEST(0x00520740, 19, FUN_00520740) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00520740;
    lab::CallMocks cm;
    cm.mock(0x00520840, (void*)&lab::MockU32<0x00520840, uint32_t>::fn);
    cm.sites({0x00520745});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00520740(self, nullptr); });
    }
}
