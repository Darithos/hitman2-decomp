// Differential test: FUN_0059c020 (0x0059C020, __thiscall, two stack arguments, RET 8) against the original code. EAX = this (compared in full). Vtable constant stored at +0, two 12-byte
// vectors copied to +4 and +0x10. A third of the cases make the sources overlap the destination (pointers into the same block), so the read/store order of the original is checked.
#include "lab.h"
#include "../../src/engine/FUN_0059c020.cpp"

LAB_TEST(0x0059C020, 53, FUN_0059c020) {
    typedef void*(__thiscall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x0059C020;
    alignas(16) uint8_t self[0x60], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint8_t* p = src;
        const uint8_t* q = src + 0x10;
        if (c.rng.below(3) == 0) { p = self + 4 * c.rng.below(8); q = self + 4 * c.rng.below(8); }
        else if (c.rng.below(2) == 0) { p = self + 4 * c.rng.below(8); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p, q); }, [&] { return h2::impl::FUN_0059c020(self, nullptr, p, q); });
    }
}
