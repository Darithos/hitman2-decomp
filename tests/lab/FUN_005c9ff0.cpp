// Differential test: FUN_005c9ff0 (0x005C9FF0) against the original code (__thiscall, no stack argument, plain RET). Header word at +4 driven through sign clear / sign set with bit 30 clear /
// sign set with bit 30 set (and the boundaries 0x7FFFFFFF / 0x80000000 / 0xC0000000); the element count at +0x10 is random (also 0 / 0xFFFFFFFF). The result is a pointer, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005c9ff0.cpp"

LAB_TEST(0x005C9FF0, 29, FUN_005c9ff0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C9FF0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[5] = {0x7FFFFFFFu, 0x80000000u, 0xC0000000u, 0x40000000u, 0u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 4, special[c.rng.below(5)]);
        if (c.rng.below(6) == 0) lab::put32(self, 0x10, c.rng.below(2) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c9ff0(self, nullptr); });
    }
}
