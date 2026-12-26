// Differential test: FUN_005faec0 (0x005FAEC0): for i < [this+0x17D] (signed, re-read each iteration) write, in the record at p = this+0x4F+0x5B*i: byte [p+9] = 0, dword [p] = this,
// byte [p-0x19] = 0; then byte [this+0x181] = 0. EAX = the count when it is <= 0, else the final p. The count is driven through negative, zero and 1..9 (a block big enough for 9 records);
// the whole block is the post-state, so every store (offset, width, value) is compared. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005faec0.cpp"

LAB_TEST(0x005FAEC0, 50, FUN_005faec0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAEC0;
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005faec0(self, nullptr); });
    }
}
