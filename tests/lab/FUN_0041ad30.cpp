// Differential test: FUN_0041ad30 (0x0041AD30) against the original code: three dwords cleared, EAX = 0 (full EAX compared; a random value is in EAX/EDX before the call).
#include "lab.h"
#include "../../src/engine/FUN_0041ad30.cpp"

LAB_TEST(0x0041AD30, 12, FUN_0041ad30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041AD30;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041ad30(self, nullptr); });
    }
}
