// Differential test: FUN_005e7a90 (0x005E7A90, __thiscall, no argument, plain RET) against the original code: `return [this+8] - [this+4]` (wrapping differences driven; EAX in full).
#include "lab.h"
#include "../../src/engine/FUN_005e7a90.cpp"

LAB_TEST(0x005E7A90, 7, FUN_005e7a90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E7A90;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, lab::get32(self, 4));        // length 0
        if (c.rng.below(6) == 0) lab::put32(self, 8, 0u);                          // end < begin: wraps
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e7a90(self, nullptr); });
    }
}
