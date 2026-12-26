// Differential test: ZMoveOnSpline_vf192 (0x00593370) against the original code, with a mock vtable for slot 177.
#include "lab.h"
#include "../../src/player/ZMoveOnSpline_vf192.cpp"

LAB_TEST(0x00593370, 34, ZMoveOnSpline_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00593370;
    lab::MockVT vt;
    vt.set(177, (void*)&lab::MockU32<177, uint32_t>::fn);                            // its EAX is the function's result
    alignas(16) uint8_t self[0x1A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x17B, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf192(self, nullptr); });
    }
}
