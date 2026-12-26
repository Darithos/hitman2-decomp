// Differential test: FUN_005e7a50 (0x005E7A50, __thiscall, two arguments, RET 8) against the original code: [this+4] = a ; [this+8] = a + b ; EAX = a + b (full, wrapping sums driven).
#include "lab.h"
#include "../../src/engine/FUN_005e7a50.cpp"

LAB_TEST(0x005E7A50, 19, FUN_005e7a50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E7A50;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        if (c.rng.below(4) == 0) b = 0u - a;                       // a + b wraps to 0
        if (c.rng.below(6) == 0) a = 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_005e7a50(self, nullptr, a, b); });
    }
}
