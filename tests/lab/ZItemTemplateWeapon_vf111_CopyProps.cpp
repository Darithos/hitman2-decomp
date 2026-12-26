// Differential test: ZItemTemplateWeapon_vf111_CopyProps (0x00503E90) against the original code. A bare `jmp 0x00475360` (callee RET 4 = one stack argument): the site is
// rewritten to a mock that logs ECX and the argument and returns a scripted full EAX. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf111_CopyProps.cpp"

LAB_TEST(0x00503E90, 5, ZItemTemplateWeapon_vf111_CopyProps) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00503E90;
    lab::CallMocks cm;
    cm.mock(0x00475360, (void*)&lab::MockU32<0x00475360, uint32_t>::fn);
    cm.sites({0x00503E90});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZItemTemplateWeapon_vf111_CopyProps(self, nullptr, a1); });
    }
}
