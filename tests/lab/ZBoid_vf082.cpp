// Differential test: ZBoid_vf082 (0x004F57D0) against the original code. vf67 (slot 67, four stack args) is a vtable mock; the tail jump 0x004F57E6 -> 0x0047C7D0 (__thiscall, no args)
// is mocked: it logs `this` and returns a random full EAX (the real callee overwrites EAX on its first instruction, so the vf67 result is dead).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoid_vf082.cpp"

LAB_TEST(0x004F57D0, 27, ZBoid_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F57D0;
    lab::MockVT vt;
    vt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0047C7D0, (void*)&lab::MockU32<0x0047C7D0>::fn);
    cm.sites({0x004F57E6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoid_vf082(self, nullptr); });
    }
}
