// Differential test: FUN_00613320 (0x00613320) against the original code (__thiscall, one stack argument, RET 4): 0 -> 0, the current entry (this+0x24) -> -1, else
// (entry - this->0x20) / 479 (truncated toward zero) + 1. The argument is driven to 0, to the current entry, to base + k*479 + r around the quotient boundaries (negative quotients too) and
// to random values. Pure arithmetic: the argument values are never dereferenced. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00613320.cpp"

LAB_TEST(0x00613320, 49, FUN_00613320) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00613320;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t base = c.rng.u32();
        const uint32_t curp = c.rng.u32();
        lab::put32(self, 0x20, base);
        lab::put32(self, 0x24, curp);
        uint32_t arg;
        switch (c.rng.below(6)) {
            case 0: arg = 0; break;
            case 1: arg = curp; break;
            case 2: arg = c.rng.u32(); break;
            default: {
                const int32_t k = (int32_t)c.rng.below(40) - 12;
                const int32_t r = (c.rng.below(2) == 0) ? (int32_t)c.rng.below(960) - 480 : (int32_t)c.rng.below(5) - 2 + 479 * (int32_t)c.rng.below(2);
                arg = base + (uint32_t)(k * 479 + r);
                break;
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00613320(self, nullptr, arg); });
    }
}
