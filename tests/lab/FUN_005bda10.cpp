// Differential test: FUN_005bda10 (0x005BDA10): this->0x50 = v, EAX = v (full 32 bits compared).
#include "lab.h"
#include "../../src/engine/FUN_005bda10.cpp"

LAB_TEST(0x005BDA10, 10, FUN_005bda10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BDA10;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i & 7) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005bda10(self, nullptr, v); });
    }
}
