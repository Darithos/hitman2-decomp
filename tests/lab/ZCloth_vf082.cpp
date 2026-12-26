// Differential test: ZCloth_vf082 (0x00435F10) against the original code. Lab v2: the direct call 0x00435F20 (SEH frame, 1057 bytes) is mocked: it logs ECX = this and the
// argument (1) and returns a random full-EAX value, which the thunk must hand back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCloth_vf082.cpp"

LAB_TEST(0x00435F10, 8, ZCloth_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00435F10;
    lab::CallMocks cm;
    cm.mock(0x00435F20, (void*)&lab::MockU32<0x00435F20, uint32_t>::fn);    // __thiscall, 1 stack arg, full EAX result
    cm.sites({0x00435F12});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCloth_vf082(self, nullptr); });
    }
}
