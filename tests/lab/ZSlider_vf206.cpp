// Differential test: ZSlider_vf206 (0x004C2F80) against the original code, with a mock vtable for slots 207 and 211.
#include "lab.h"
#include "../../src/engine/ZSlider_vf206.cpp"

LAB_TEST(0x004C2F80, 53, ZSlider_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, int32_t);
    const Fn original = (Fn)0x004C2F80;
    lab::MockVT vt;
    vt.set(207, (void*)&lab::MockVoid<207, uint32_t>::fn);
    vt.set(211, (void*)&lab::MockU32<211, uint32_t>::fn);            // its result is the function's EAX
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const int32_t lo = (int32_t)c.rng.u32(), hi = (c.rng.below(3) == 0) ? (int32_t)c.rng.u32() : lo + (int32_t)c.rng.below(100);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lo, hi); }, [&] { return h2::impl::ZSlider_vf206(self, nullptr, lo, hi); });
    }
}
