// Differential test: FUN_005e55e0 (0x005E55E0) against the original code (__thiscall, no argument, plain RET): ((this->0x24) ? (this->0x24)->0x24 : 0). Both paths; the inner pointer
// refers to a mock block. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e55e0.cpp"

LAB_TEST(0x005E55E0, 14, FUN_005e55e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E55E0;
    alignas(16) uint8_t self[0x40], inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        if (c.rng.below(3) == 0) lab::put32(self, 0x24, 0);
        else lab::putp(self, 0x24, inner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e55e0(self, nullptr); });
    }
}
