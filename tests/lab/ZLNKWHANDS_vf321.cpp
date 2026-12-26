// Differential test: ZLNKWHANDS_vf321 (0x00484960) against the original code, with indexes below 0, in 0..3 and above 3.
// EAX is compared in full: the vf135 mock returns a scripted 32-bit value, which is what the original leaves in EAX.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf321.cpp"

LAB_TEST(0x00484960, 43, ZLNKWHANDS_vf321) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x00484960;
    lab::MockVT vt;
    vt.set(135, (void*)&lab::MockU32<135, uint32_t, uint32_t>::fn);   // its result is the function's EAX
    alignas(16) uint8_t self[0x290];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = c.rng.below(4);
        const int32_t index = (m == 0) ? (int32_t)c.rng.u32() : (m == 1) ? -(int32_t)c.rng.below(5) : (int32_t)c.rng.below(7);   // negatives, 0..3 and beyond
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::ZLNKWHANDS_vf321(self, nullptr, index); });
    }
}
