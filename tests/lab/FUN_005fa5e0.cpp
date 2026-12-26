// Differential test: FUN_005fa5e0 (0x005FA5E0): EAX = ([this+0x4099] == 1) ? 0 : [this+0x4099] + 1 (full 32-bit EAX). Boundary values 0, 1, 2, 0xFFFFFFFF are driven explicitly.
#include "lab.h"
#include "../../src/engine/FUN_005fa5e0.cpp"

LAB_TEST(0x005FA5E0, 16, FUN_005fa5e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA5E0;
    static const uint32_t special[] = {0u, 1u, 2u, 3u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x100u};
    alignas(16) uint8_t self[0x4100];
    lab::Scene sc;
    sc.add(self + 0x4090, 0x10);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x4090, 0x10);
        if (c.rng.below(2) == 0) lab::put32(self, 0x4099, special[c.rng.below(sizeof special / sizeof special[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa5e0(self, nullptr); });
    }
}
