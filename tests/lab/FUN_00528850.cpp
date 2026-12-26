// Differential test: FUN_00528850 (0x00528850, setter, thiscall RET 4): this->[0x14] = v ; EAX = v (full EAX). v is any bit pattern (it is moved with plain `mov`, no x87).
#include "lab.h"
#include "../../src/engine/FUN_00528850.cpp"

LAB_TEST(0x00528850, 10, FUN_00528850) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00528850;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i % 3 == 0) ? lab::specialF32(c.rng) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_00528850(self, nullptr, v); });
    }
}
