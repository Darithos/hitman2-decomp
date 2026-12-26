// Differential test: FUN_0041ad10 (0x0041AD10) against the original code: three stores, EAX = a2 (full EAX compared; the first draft of the reimplementation assumed `EAX untouched`: the lab caught it).
#include "lab.h"
#include "../../src/engine/FUN_0041ad10.cpp"

LAB_TEST(0x0041AD10, 24, FUN_0041ad10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0041AD10;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_0041ad10(self, nullptr, a1, a2, a3); });
    }
}
