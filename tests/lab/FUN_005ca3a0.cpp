// Differential test: FUN_005ca3a0 (0x005CA3A0) against the original code (__thiscall, one stack argument, RET 4): EAX = [this+8] + [a] + 1 (32-bit wrap); full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca3a0.cpp"

LAB_TEST(0x005CA3A0, 16, FUN_005ca3a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA3A0;
    alignas(16) uint8_t self[0x20], arg[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        if (c.rng.below(8) == 0) { lab::put32(self, 8, 0xFFFFFFFFu); lab::put32(arg, 0, 0u); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca3a0(self, nullptr, arg); });
    }
}
