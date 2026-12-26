// Differential test: FUN_005f9810 (0x005F9810, setter this[3] = value) against the original code (__thiscall, one stack argument, RET 4; EAX = the argument in full).
#include "lab.h"
#include "../../src/engine/FUN_005f9810.cpp"

LAB_TEST(0x005F9810, 10, FUN_005f9810) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9810;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005f9810(self, nullptr, v); });
    }
}
