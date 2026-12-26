// Differential test: FUN_0040c8f0 (0x0040C8F0) against the original code. thiscall, no stack arguments; initialises 4 fields; EAX = this (full dword compared).
#include "lab.h"
#include "../../src/engine/FUN_0040c8f0.cpp"

LAB_TEST(0x0040C8F0, 24, FUN_0040c8f0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040C8F0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0040c8f0(self, nullptr); });
    }
}
