// Differential test: FUN_00583570 (0x00583570, RET 4) against the original code: constructor body, [this+4] = 1, [this+8] = 0, [this] = 0x0065D9B0, EAX = this (full EAX, compared for two
// different `this` blocks). The stack argument is random and never read.
#include "lab.h"
#include "../../src/engine/FUN_00583570.cpp"

LAB_TEST(0x00583570, 25, FUN_00583570) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00583570;
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00583570(self, nullptr, a); });
    }
}
