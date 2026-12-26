// Differential test: FUN_0040cb50 (0x0040CB50, this+0x18 = a, this+0x1C = b, EAX = this, RET 8) against the original code. A random 0x30-byte object (the post-state shows
// both stores, their order of arguments and that nothing else is written); EAX is compared in full.
// Size 19 checked against the exe bytes with capstone: the last instruction is `ret 8` at 0x0040CB60 (3 bytes); 0x0040CB63.. is padding up to the next function.
#include "lab.h"
#include "../../src/engine/FUN_0040cb50.cpp"

LAB_TEST(0x0040CB50, 19, FUN_0040cb50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040CB50;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_0040cb50(self, nullptr, a, b); });
    }
}
