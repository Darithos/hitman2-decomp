// Differential test: ZLNKOBJ_vf194_00519E00 (0x00519E00) against the original code (tail call, E9/jmp site 0x00519E00).
//   0x0045EC80 is mocked (the jmp site is rewritten to the mock): the mock logs ECX (`this`) and every stack argument and returns a random full EAX, which must come back
//   unchanged in EAX (all 32 bits compared). The mock pops 0 argument dword(s) like the real callee, so a wrong argument count would unbalance the stack.
//   `this` is a random dword in the field the original loads ECX from, so a wrong offset shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf194_00519E00.cpp"

LAB_TEST(0x00519E00, 5, ZLNKOBJ_vf194_00519E00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00519E00;
    lab::CallMocks cm;
    cm.mock(0x0045EC80, (void*)&lab::MockU32<0x0045EC80>::fn);
    cm.sites({0x00519E00});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf194_00519E00(self, nullptr); });
    }
}
