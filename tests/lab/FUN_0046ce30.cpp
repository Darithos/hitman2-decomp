// Differential test: FUN_0046ce30 (0x0046CE30, __thiscall, two stack arguments, RET 8; vtable-only) against the original code. Range record: +4 = +8 = start, +0xC = start + length,
// +0x10 = length, byte +0x14 = 1; EAX = start + length (full). The block is filled with random bytes first, so the one-byte store at +0x14 and the untouched neighbours are compared.
#include "lab.h"
#include "../../src/engine/FUN_0046ce30.cpp"

LAB_TEST(0x0046CE30, 29, FUN_0046ce30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046CE30;
    alignas(16) uint8_t self[0x28];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        if (i % 5 == 0) a = c.rng.below(3);
        if (i % 7 == 0) b = 0u - a;                    // start + length wraps to 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_0046ce30(self, nullptr, a, b); });
    }
}
