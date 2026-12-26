// Differential test: FUN_0040ea20 (0x0040EA20) against the original code. A constant -1 stub with four ignored stack arguments (RET 0x10): full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0040ea20.cpp"

LAB_TEST(0x0040EA20, 6, FUN_0040ea20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040EA20;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d, e); }, [&] { return h2::impl::FUN_0040ea20(self, nullptr, a, b, d, e); });
    }
}
