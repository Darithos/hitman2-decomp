// Differential test: ZMoveOnSpline_vf193 (0x005933A0) against the original code, with a mock vtable for slot 177.
#include "lab.h"
#include "../../src/player/ZMoveOnSpline_vf193.cpp"

LAB_TEST(0x005933A0, 34, ZMoveOnSpline_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005933A0;
    lab::MockVT vt;
    vt.set(177, (void*)&lab::MockU32<177, uint32_t>::fn);                            // its EAX is the function's result
    alignas(16) uint8_t self[0x1A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x183, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf193(self, nullptr); });
    }
}
