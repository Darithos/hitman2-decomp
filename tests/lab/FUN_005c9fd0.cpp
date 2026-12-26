// Differential test: FUN_005c9fd0 (0x005C9FD0) against the original code (__thiscall, no stack argument, plain RET). The header word at +4 is driven across the sign boundary (0x7FFFFFFF,
// 0x80000000, 0, -1, random with each of bits 31 / 30 set or clear); EAX (0 or [this+0xC]) is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005c9fd0.cpp"

LAB_TEST(0x005C9FD0, 19, FUN_005c9fd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C9FD0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[6] = {0x7FFFFFFFu, 0x80000000u, 0u, 0xFFFFFFFFu, 0x40000000u, 0xC0000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 4, special[c.rng.below(6)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c9fd0(self, nullptr); });
    }
}
