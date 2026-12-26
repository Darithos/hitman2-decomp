// Differential test: FUN_0054f430 (0x0054F430) against the original code. Virtual slot 9 of the object is mocked (MockU32, no stack argument) and so is the direct callee 0x0054F3A0
// (__thiscall, RET 4: ECX and the one argument are logged); EAX = the callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054f430.cpp"

LAB_TEST(0x0054F430, 18, FUN_0054f430) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054F430;
    lab::CallMocks cm;
    cm.mock(0x0054F3A0, (void*)&lab::MockU32<0x0054F3A0, uint32_t>::fn);
    cm.sites({0x0054F43B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054f430(self, nullptr); });
    }
}
