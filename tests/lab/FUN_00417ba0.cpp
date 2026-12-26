// Differential test: FUN_00417ba0 (0x00417BA0, __thiscall, no stack argument, plain RET) against the original. Direct callees mocked: 0x00416520 (0x00417BA3, no argument), 0x00421C30
// (0x00417BCA, no argument, ECX = [this+0x98]), 0x00417880 twice (0x00417BE1 / 0x00417BED, RET 4, the arguments are the ADDRESSES 0x006A8C80 / 0x006A8C7C); virtual slots 76 (1 arg), 12, 7 (1 arg)
// and 16 (1 arg) of `this` and slot 4 (no arg) of the sub-object at this+0x1E0B are mocked. The slot mocks are plain-pop mocks (RET n = the pushed arguments). Global 0x006A8C7C is a
// declared dword (read once as the argument of slot 76). The sub-object pointer fields hold test blocks; EAX = 0 in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00417ba0.cpp"

LAB_TEST(0x00417BA0, 128, FUN_00417ba0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00417BA0;
    lab::CallMocks cm;
    cm.mock(0x00416520, (void*)&lab::MockU32<0x00416520>::fn);
    cm.mock(0x00421C30, (void*)&lab::MockU32<0x00421C30>::fn);
    cm.mock(0x00417880, (void*)&lab::MockU32<0x00417880, uint32_t>::fn);
    cm.sites({0x00417BA3, 0x00417BCA, 0x00417BE1, 0x00417BED});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2000];
    alignas(16) uint8_t sub[0x40];
    alignas(16) uint8_t eng[0x40];
    lab::MockVT vt, svt;
    vt.set(76, (void*)&lab::MockU32<76, uint32_t>::fn);
    vt.set(12, (void*)&lab::MockU32<12>::fn);
    vt.set(7, (void*)&lab::MockU32<7, uint32_t>::fn);
    vt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    svt.set(4, (void*)&lab::MockU32<104>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.global(0x006A8C7C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(sub, 0, svt.slot);
        lab::putp(self, 0x1E0B, sub);
        lab::putp(self, 0x98, eng);                                 // only passed on as ECX
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00417ba0(self, nullptr); });
    }
}
