// Differential test: FUN_005dc4c0 (0x005DC4C0, __thiscall, one stack argument, RET 4) against the original code: [this] = *a1 * [this] (low 32 bits of the signed multiply), EAX = a1.
// Special values (0, 1, -1, INT_MIN, INT_MAX, random); a1 sometimes aliases this (the cell is squared).
#include "lab.h"
#include "../../src/engine/FUN_005dc4c0.cpp"

LAB_TEST(0x005DC4C0, 14, FUN_005dc4c0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005DC4C0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arg[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    static const uint32_t sp[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 2u, 0x10000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        if (c.rng.below(3) == 0) lab::put32(self, 0, sp[c.rng.below(sizeof sp / sizeof sp[0])]);
        if (c.rng.below(3) == 0) lab::put32(arg, 0, sp[c.rng.below(sizeof sp / sizeof sp[0])]);
        const void* a1 = (c.rng.below(6) == 0) ? (const void*)self : (const void*)arg;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dc4c0(self, nullptr, (uint32_t)(uintptr_t)a1); });
    }
}
