// Differential test: FUN_005b2900 (0x005B2900) against the original code. __thiscall, no argument, plain RET; EAX = this (compared in full); the dword at +0 and the byte at +4 are written.
#include "lab.h"
#include "../../src/engine/FUN_005b2900.cpp"

LAB_TEST(0x005B2900, 11, FUN_005b2900) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B2900;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005b2900(self, nullptr); });
    }
}
