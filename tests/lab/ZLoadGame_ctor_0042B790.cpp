// Differential test: ZLoadGame_ctor_0042B790 (0x0042B790) against the original code; the helper at 0x0042B9B0 runs as original code in both versions.
#include "lab.h"
#include "../../src/game/ZLoadGame_ctor_0042B790.cpp"

LAB_TEST(0x0042B790, 49, ZLoadGame_ctor_0042B790) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042B790;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZLoadGame_ctor_0042B790(self, nullptr, a1, a2); });
    }
}
