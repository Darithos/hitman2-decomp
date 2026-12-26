// Differential test: FUN_005e8ca0 (0x005E8CA0, __thiscall, one argument, RET 4) against the original code: `return [this+0x94] + a` (wrapping sums driven; full EAX).
#include "lab.h"
#include "../../src/engine/FUN_005e8ca0.cpp"

LAB_TEST(0x005E8CA0, 13, FUN_005e8ca0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E8CA0;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        if (c.rng.below(5) == 0) a = 0u - lab::get32(self, 0x94);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005e8ca0(self, nullptr, a); });
    }
}
