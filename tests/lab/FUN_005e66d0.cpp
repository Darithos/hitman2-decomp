// Differential test: FUN_005e66d0 (0x005E66D0) against the original code (__thiscall, no argument, plain RET):
//   v = 0x005E7880(ECX = this, [[this+0x84]+0x34]) ; [this+0x94] = v ; return v
// 0x005E7880 (__thiscall, one argument, RET 4, EAX written in full) is mocked and returns a random value; [this+0x84] points at a mock block. Full EAX and the stored dword compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e66d0.cpp"

LAB_TEST(0x005E66D0, 26, FUN_005e66d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E66D0;
    lab::CallMocks cm;
    cm.mock(0x005E7880, (void*)&lab::MockU32<0x005E7880, uint32_t>::fn);
    cm.sites({0x005E66DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], t[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t, sizeof t);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t, sizeof t);
        lab::putp(self, 0x84, t);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e66d0(self, nullptr); });
    }
}
