// Differential test: ZMoveOnSpline_vf172 (0x005929E0) against the original code. Lab v2: the one direct call (0x00597760, __thiscall, RET 12 = 3 stack dwords,
// `this` = this->0x5C) is mocked; both sides log its `this` and its three arguments. EAX (= the 4th argument) and the store at this->0xC4 are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf172.cpp"

LAB_TEST(0x005929E0, 40, ZMoveOnSpline_vf172) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);    // RET 16
    const Fn original = (Fn)0x005929E0;
    lab::CallMocks cm;
    cm.mock(0x00597760, (void*)&lab::MockU32<0x00597760, uint32_t, uint32_t, uint32_t>::fn);    // result ignored by the original (it reloads EAX from the stack)
    cm.sites({0x005929F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t sub[0x40];                                   // what this->0x5C points at (the mock does not touch it, but it must be the call's `this`)
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0x5C, (i & 3) == 0 ? nullptr : (void*)sub);  // also a null / random-looking `this` for the callee: it is only passed on
        if ((i & 3) == 1) lab::put32(self, 0x5C, c.rng.u32());
        uint32_t a[4];
        for (auto& x : a) x = (i & 1) ? lab::specialF32(c.rng) : c.rng.u32();    // raw dwords: NaN bit patterns must pass through untouched
        if (i % 11 == 0) a[3] = 0;
        if (i % 13 == 0) a[3] = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3]); },
                  [&] { return h2::impl::ZMoveOnSpline_vf172(self, nullptr, a[0], a[1], a[2], a[3]); });
    }
}
