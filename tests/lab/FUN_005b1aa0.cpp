// Differential test: FUN_005b1aa0 (0x005B1AA0) against the original code. __thiscall constructor, RET 8, EAX = this (compared in full), four dwords written.
#include "lab.h"
#include "../../src/engine/FUN_005b1aa0.cpp"

LAB_TEST(0x005B1AA0, 32, FUN_005b1aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B1AA0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005b1aa0(self, nullptr, a, b); });
    }
}
