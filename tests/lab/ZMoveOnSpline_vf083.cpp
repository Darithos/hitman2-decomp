// Differential test: ZMoveOnSpline_vf083 (0x005954F0) against the original code (tail call, E9/jmp site 0x005954F0).
//   0x00592780 is mocked (the jmp site is rewritten to the mock): the mock logs ECX (`this`) and every stack argument and returns a random full EAX, which must come back
//   unchanged in EAX (all 32 bits compared). The mock pops 0 argument dword(s) like the real callee, so a wrong argument count would unbalance the stack.
//   `this` is a random dword in the field the original loads ECX from, so a wrong offset shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf083.cpp"

LAB_TEST(0x005954F0, 5, ZMoveOnSpline_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005954F0;
    lab::CallMocks cm;
    cm.mock(0x00592780, (void*)&lab::MockU32<0x00592780>::fn);
    cm.sites({0x005954F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf083(self, nullptr); });
    }
}
