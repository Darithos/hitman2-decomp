// Differential test: ZHITMAN2_PopControlMode (0x00520870, plain RET) against the original code. Random object; EAX = the old top of the mode stack is compared in full; the shifted dwords
// (and the untouched +0x11FC) through the post-state.
#include "lab.h"
#include "../../src/player/ZHITMAN2_PopControlMode.cpp"

LAB_TEST(0x00520870, 37, ZHITMAN2_PopControlMode) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00520870;
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_PopControlMode(self, nullptr); });
    }
}
