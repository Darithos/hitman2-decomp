// Differential test: CEndCredits_OnWindowClose (0x00551400) against the original code. Slot 48 of the window object at this+0xA2 is mocked (RET 4, logs the receiver and the argument 1) and
// so is the direct callee 0x0054C320 (RET 8, logs ECX and both arguments; returns a random full EAX, which must come back as EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CEndCredits_OnWindowClose.cpp"

LAB_TEST(0x00551400, 40, CEndCredits_OnWindowClose) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00551400;
    lab::CallMocks cm;
    cm.mock(0x0054C320, (void*)&lab::MockU32<0x0054C320, uint32_t, uint32_t>::fn);
    cm.sites({0x0055141F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    alignas(16) uint8_t self[0x100], win[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(win, sizeof win);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, win, sizeof win);
        lab::putp(win, 0, vt.slot);
        lab::putp(self, 0xA2, win);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CEndCredits_OnWindowClose(self, nullptr, a1, a2); });
    }
}
