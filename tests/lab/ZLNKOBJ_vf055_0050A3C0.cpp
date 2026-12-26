// Differential test: ZLNKOBJ_vf055_0050A3C0 (0x0050A3C0) against the original code (tail call, E9/jmp site 0x0050A3C0).
//   0x00484A40 is mocked (the jmp site is rewritten to the mock): the mock logs ECX (`this`) and every stack argument and returns a random full EAX, which must come back
//   unchanged in EAX (all 32 bits compared). The mock pops 4 argument dword(s) like the real callee, so a wrong argument count would unbalance the stack.
//   `this` is a random dword in the field the original loads ECX from, so a wrong offset shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf055_0050A3C0.cpp"

LAB_TEST(0x0050A3C0, 5, ZLNKOBJ_vf055_0050A3C0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050A3C0;
    lab::CallMocks cm;
    cm.mock(0x00484A40, (void*)&lab::MockU32<0x00484A40, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050A3C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        const uint32_t a2 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        const uint32_t a3 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        const uint32_t a4 = (i & 7) == 0 ? 0xFFFFFFFFu : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZLNKOBJ_vf055_0050A3C0(self, nullptr, a1, a2, a3, a4); });
    }
}
