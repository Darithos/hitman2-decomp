// Differential test: ZHITMAN2_SetupCameraLowPrios (0x00520A90, plain RET) against the original code. The mode at +0x11F0 is 3, 1 or another value (0, 2, random); EAX = the mode is compared
// in full; the two unaligned float slots +0x11E5 / +0x11E9 through the post-state.
#include "lab.h"
#include "../../src/player/ZHITMAN2_SetupCameraLowPrios.cpp"

LAB_TEST(0x00520A90, 58, ZHITMAN2_SetupCameraLowPrios) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00520A90;
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        static const uint32_t modes[] = {3, 1, 0, 2, 4, 0xFFFFFFFFu};
        const uint32_t k = c.rng.below(8);
        lab::put32(self, 0x11F0, k < 6 ? modes[k] : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_SetupCameraLowPrios(self, nullptr); });
    }
}
