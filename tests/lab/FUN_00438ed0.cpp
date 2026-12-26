// Differential test: FUN_00438ed0 (0x00438ED0) against the original code (__thiscall, one stack argument, RET 4). n == 0 returns 0 without reading `this` (driven with an unreadable
// `this`); otherwise [this+0x3C] + n*0x7C - 0x7C with 32-bit wrap-around (n and the base are random 32-bit values and boundary values).
#include "lab.h"
#include "../../src/engine/FUN_00438ed0.cpp"

LAB_TEST(0x00438ED0, 24, FUN_00438ed0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00438ED0;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = c.rng.below(300); break;
            case 3: n = 0xFFFFFFFFu; break;
            default: n = c.rng.u32(); break;
        }
        if (c.rng.below(5) == 0) lab::put32(self, 0x3C, c.rng.below(2) ? 0u : 0xFFFFFFFFu);
        void* const s = (n == 0 && c.rng.below(2)) ? (void*)(uintptr_t)0xDEAD0000u : (void*)self;      // `this` is not read when n == 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, n); }, [&] { return h2::impl::FUN_00438ed0(s, nullptr, n); });
    }
}
