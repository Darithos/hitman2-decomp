// Differential test: ZCONTROL_vf105 (0x004BF0A0) against the original code. The tail jump 0x004BF0A8 -> 0x0043F9A0 (__thiscall, 5 stack args, RET 0x14) is mocked: it logs this and all five
// arguments (so a wrong order / count / a modified 5th argument shows) and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf105.cpp"

LAB_TEST(0x004BF0A0, 13, ZCONTROL_vf105) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BF0A0;
    lab::CallMocks cm;
    cm.mock(0x0043F9A0, (void*)&lab::MockU32<0x0043F9A0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004BF0A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZCONTROL_vf105(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
