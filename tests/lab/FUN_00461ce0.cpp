// Differential test: FUN_00461ce0 (0x00461CE0, __thiscall(a, b, c, d), RET 0x10) against the original code. No calls, no globals. The counter this+0x6B3 is driven over 0..0x41, a few small
// negative values (signed `jge`: they are accepted and write before the table, inside the block), 0x3F/0x40 (the boundary) and a huge positive value (table full path). EAX compared in full:
// n when full, else the third argument.
#include "lab.h"
#include "../../src/engine/FUN_00461ce0.cpp"

LAB_TEST(0x00461CE0, 114, FUN_00461ce0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)(uintptr_t)0x00461CE0;
    alignas(16) uint8_t self[0x700];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t n;
        switch (c.rng.below(6)) {
            case 0: n = (int32_t)c.rng.below(0x42); break;
            case 1: n = -1 - (int32_t)c.rng.below(5); break;
            case 2: n = 0x3F; break;
            case 3: n = 0x40; break;
            case 4: n = (int32_t)(0x41u + c.rng.below(1000)); break;
            default: n = (int32_t)(0x7FFFFFFF - c.rng.below(4)); break;
        }
        lab::put32(self, 0x6B3, (uint32_t)n);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, a, b, cc, d); },
                  [&] { return h2::impl::FUN_00461ce0(self, nullptr, a, b, cc, d); });
    }
}
