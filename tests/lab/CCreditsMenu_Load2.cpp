// Differential test: CCreditsMenu_Load2 (0x00550D70) against the original code. Virtual slot 9 of the object is mocked (MockU32, no stack argument) and so is the direct callee 0x00550C90
// (__thiscall, RET 4: ECX and the one argument are logged); EAX = the callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCreditsMenu_Load2.cpp"

LAB_TEST(0x00550D70, 18, CCreditsMenu_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00550D70;
    lab::CallMocks cm;
    cm.mock(0x00550C90, (void*)&lab::MockU32<0x00550C90, uint32_t>::fn);
    cm.sites({0x00550D7B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCreditsMenu_Load2(self, nullptr); });
    }
}
