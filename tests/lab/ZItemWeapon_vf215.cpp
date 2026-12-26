// Differential test: ZItemWeapon_vf215 (0x00477160) against the original code. Lab v2: the direct call 0x004746C0 is mocked (tests/lab/callmock.h).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf215.cpp"

LAB_TEST(0x00477160, 28, ZItemWeapon_vf215) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477160;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockZ<206>::fn);                                         // zero about half of the time
    lab::CallMocks cm;
    cm.mock(0x004746C0, (void*)&lab::MockU32<0x004746C0, uint32_t, uint32_t>::fn);   // __thiscall callee, 2 stack args, result in EAX
    cm.sites({0x00477175});                                                           // the `call 0x004746c0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf215(self, nullptr); });
    }
}
