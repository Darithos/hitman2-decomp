// Differential test: FUN_005fb040 (0x005FB040): for each of the [this+0x17D] records (signed, re-read each iteration) clear the byte at this+0x58+0x5B*i; EAX = the iteration count, or 0
// when the count is <= 0. The count is driven through negative, zero and 1..9; the whole block is the post-state. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005fb040.cpp"

LAB_TEST(0x005FB040, 35, FUN_005fb040) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB040;
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0; break;
            case 1: n = -1 - (int32_t)c.rng.below(5); break;
            case 2: n = (int32_t)0x80000000; break;
            default: n = 1 + (int32_t)c.rng.below(9); break;
        }
        lab::put32(self, 0x17D, (uint32_t)n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb040(self, nullptr); });
    }
}
