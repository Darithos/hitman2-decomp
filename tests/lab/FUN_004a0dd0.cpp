// Differential test: FUN_004a0dd0 (0x004A0DD0) against the original code. __thiscall, no stack argument, plain RET, no calls, no globals. Reads this+0 (page size) and this+8 (count),
// writes this+0xC. Driven: size 0 (EAX = count), size 1, small positive / negative sizes and counts (negative quotient -> second store of 0), exact multiples, wrapping sums, large values.
// INT_MIN / -1 is not driven (#DE in both). EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004a0dd0.cpp"

LAB_TEST(0x004A0DD0, 41, FUN_004a0dd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A0DD0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    const int32_t special[] = {0, 1, -1, 2, -2, 0x7FFFFFFF, (int32_t)0x80000000, 0x7FFFFFFE, 100, -100};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t s = (c.rng.below(3) == 0) ? special[c.rng.below(10)] : (int32_t)c.rng.below(41) - 20;
        int32_t n = (c.rng.below(3) == 0) ? special[c.rng.below(10)] : (int32_t)c.rng.below(201) - 100;
        if (c.rng.below(8) == 0) s = (int32_t)c.rng.u32();
        if (c.rng.below(8) == 0) n = (int32_t)c.rng.u32();
        if (s == -1 && (int32_t)((uint32_t)n + (uint32_t)s - 1u) == (int32_t)0x80000000) n = 5;      // INT_MIN / -1 would trap
        lab::put32(self, 0, (uint32_t)s);
        lab::put32(self, 8, (uint32_t)n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004a0dd0(self, nullptr); });
    }
}
