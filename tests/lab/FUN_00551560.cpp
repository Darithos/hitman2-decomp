// Differential test: FUN_00551560 (0x00551560) against the original code. Virtual slot 9 of the object is mocked (MockU32, no stack argument) and so is the direct callee 0x005514F0
// (__thiscall; its real code tail-jumps into a virtual method that pops the single stack argument, so the mock takes one argument: ECX and the argument are logged);
// EAX = the callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00551560.cpp"

LAB_TEST(0x00551560, 18, FUN_00551560) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00551560;
    lab::CallMocks cm;
    cm.mock(0x005514F0, (void*)&lab::MockU32<0x005514F0, uint32_t>::fn);
    cm.sites({0x0055156B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00551560(self, nullptr); });
    }
}
