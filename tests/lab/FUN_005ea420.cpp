// Differential test: FUN_005ea420 (0x005EA420, __thiscall, no argument) against the original code: [this+0x10] + 4*[this+8] - [this+0xC] + 9 (wraps mod 2^32), compared in full. Boundary
// values (0, 0xFFFFFFFF, 0x40000000 for the *4 overflow) are driven on each field. No writes.
#include "lab.h"
#include "../../src/engine/FUN_005ea420.cpp"

LAB_TEST(0x005EA420, 16, FUN_005ea420) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EA420;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kSpecial[] = {0u, 1u, 0xFFFFFFFFu, 0x40000000u, 0x3FFFFFFFu, 0x80000000u, 9u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 3 == 0) lab::put32(self, 0x10, kSpecial[c.rng.below(7)]);
        if (i % 4 == 0) lab::put32(self, 0x08, kSpecial[c.rng.below(7)]);
        if (i % 5 == 0) lab::put32(self, 0x0C, kSpecial[c.rng.below(7)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ea420(self, nullptr); });
    }
}
