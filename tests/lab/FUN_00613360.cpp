// Differential test: FUN_00613360 (0x00613360) against the original code (__thiscall, one stack argument, RET 4): 0 -> 0, -1 -> this->0x24, else this->0x20 + 0x1DF * (n - 1) (mod 2^32).
// The argument is driven to 0, -1, small numbers, huge values (wraparound) and random bits. Pure arithmetic. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00613360.cpp"

LAB_TEST(0x00613360, 41, FUN_00613360) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00613360;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t arg;
        switch (c.rng.below(6)) {
            case 0: arg = 0; break;
            case 1: arg = 0xFFFFFFFFu; break;
            case 2: arg = c.rng.below(20); break;
            case 3: arg = 0xFFFFFFF0u + c.rng.below(16); break;
            default: arg = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00613360(self, nullptr, arg); });
    }
}
