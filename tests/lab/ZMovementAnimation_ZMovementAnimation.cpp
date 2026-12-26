// Differential test: ZMovementAnimation_ZMovementAnimation (0x0045B0F0, constructor, __thiscall, two stack arguments, RET 8) against the original code. The ZMovementBase constructor
// 0x00457BA0 (__thiscall, two stack arguments, RET 8) is mocked: it logs ECX and both arguments (so their ORDER is compared) and returns a random value that must NOT reach EAX
// (EAX = this). The vtable dword is stored after the call; the object block is compared afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMovementAnimation_ZMovementAnimation.cpp"

LAB_TEST(0x0045B0F0, 32, ZMovementAnimation_ZMovementAnimation) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0045B0F0;
    lab::CallMocks cm;
    cm.mock(0x00457BA0, (void*)&lab::MockU32<0x00457BA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0045B0FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZMovementAnimation_ZMovementAnimation(self, nullptr, a1, a2); });
    }
}
