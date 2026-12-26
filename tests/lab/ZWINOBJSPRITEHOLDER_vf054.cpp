// Differential test: ZWINOBJSPRITEHOLDER_vf054 (0x005AF530) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf054.cpp"

LAB_TEST(0x005AF530, 31, ZWINOBJSPRITEHOLDER_vf054) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005AF530;
    alignas(16) uint8_t self[0x30], cursor[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cursor, sizeof cursor);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cursor, sizeof cursor);
        if (c.rng.below(3) == 0) lab::put32(cursor, 0, 0);
        if (c.rng.coin()) lab::put32(self, 0x18, c.rng.below(6));
        lab::Both(c, sc, 0, [&] { return original(self, cursor); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf054(self, nullptr, cursor); });
    }
}
