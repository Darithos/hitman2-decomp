// Differential test: ZMotionBlur_vf082 (0x0042EE60) against the original code. Lab v2: the callee 0x005BE310 (__thiscall on the object at this+0x8, one stack arg, RET 4) is mocked:
// it logs its `this` (= the dword read from this+0x8, so the test sees which pointer was loaded) and its argument, and returns a random FULL EAX, which the original returns unchanged.
// The mock does not touch memory. EAX is compared in full (all 32 bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMotionBlur_vf082.cpp"

LAB_TEST(0x0042EE60, 11, ZMotionBlur_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // no stack args, plain RET
    const Fn original = (Fn)0x0042EE60;
    lab::CallMocks cm;
    cm.mock(0x005BE310, (void*)&lab::MockU32<0x005BE310, uint32_t>::fn);
    cm.sites({0x0042EE65});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZMotionBlur_vf082(self, nullptr); });
    }
}
