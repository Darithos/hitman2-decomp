// Differential test: ZItemWeapon_vf087 (0x00476E80) against the original code. `mov edx,[esp+4]; mov [esp+4],edx; jmp 0x004747d0` (callee RET 8 = two stack arguments): the
// jump site is rewritten to a mock that logs ECX and both arguments and returns a scripted full EAX. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf087.cpp"

LAB_TEST(0x00476E80, 13, ZItemWeapon_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00476E80;
    lab::CallMocks cm;
    cm.mock(0x004747D0, (void*)&lab::MockU32<0x004747D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00476E88});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZItemWeapon_vf087(self, nullptr, a1, a2); });
    }
}
