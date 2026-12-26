// Differential test: ZSlider_vf209 (0x004C3600) against the original code (only AL of the result is compared), around both range boundaries and with lo == hi (0/0).
#include "lab.h"
#include "../../src/engine/ZSlider_vf209.cpp"

LAB_TEST(0x004C3600, 76, ZSlider_vf209) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, uint32_t);
    const Fn original = (Fn)0x004C3600;
    lab::MockVT vt;
    vt.set(211, (void*)&lab::MockVoid<211, uint32_t>::fn);
    alignas(16) uint8_t self[0xB8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const int32_t lo = (c.rng.below(4) == 0) ? (int32_t)c.rng.u32() : (int32_t)c.rng.below(200) - 100;
        const int32_t hi = (c.rng.below(5) == 0) ? lo : (c.rng.below(5) == 0) ? (int32_t)c.rng.u32() : lo + (int32_t)c.rng.below(500);
        lab::put32(self, 0xA4, (uint32_t)lo);
        lab::put32(self, 0xA8, (uint32_t)hi);
        const uint32_t m = c.rng.below(6);
        const int32_t value = (m == 0) ? lo : (m == 1) ? hi : (m == 2) ? lo - 1 : (m == 3) ? hi + 1 : (int32_t)c.rng.below(700) - 200 + lo;   // the boundaries, just outside, and around
        const uint32_t extra = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value, extra); }, [&] { return (uint32_t)h2::impl::ZSlider_vf209(self, nullptr, value, extra); }, 0xFFu);
    }
}
