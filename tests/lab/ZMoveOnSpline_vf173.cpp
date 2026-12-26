// Differential test: ZMoveOnSpline_vf173 (0x00592A10) against the original code (tail call, E9/jmp site 0x00592A1B).
//   0x00597260 is mocked (the jmp site is rewritten to the mock): the mock logs ECX (`this`) and every stack argument and returns a random full EAX, which must come back
//   unchanged in EAX (all 32 bits compared). The mock pops 1 argument dword(s) like the real callee, so a wrong argument count would unbalance the stack.
//   `this` is a random dword in the field the original loads ECX from, so a wrong offset shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf173.cpp"

LAB_TEST(0x00592A10, 16, ZMoveOnSpline_vf173) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00592A10;
    lab::CallMocks cm;
    cm.mock(0x00597260, (void*)&lab::MockU32<0x00597260, uint32_t>::fn);
    cm.sites({0x00592A1B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZMoveOnSpline_vf173(self, nullptr, a1); });
    }
}
