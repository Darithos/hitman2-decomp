// Differential test: FUN_00613280 (0x00613280), __thiscall, one stack argument (RET 4), only its low byte is read. No calls. The object holds [this+0x24] -> record (byte +0x15 zero / non-zero),
// [this+0x1C] = n (negative, zero, 1..6), [this+0x28] -> table of 8 dwords with zeros / ones, [this+0x20] a base value. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_00613280.cpp"

LAB_TEST(0x00613280, 91, FUN_00613280) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00613280;
    alignas(16) uint8_t self[0x40], rec[0x40], tbl[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(self, 0x24, rec);
        lab::putp(self, 0x28, tbl);
        if (c.rng.coin()) rec[0x15] = 0;
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x1C, (uint32_t)(int32_t)(-(int32_t)c.rng.below(3))); break;
            default: lab::put32(self, 0x1C, 1 + c.rng.below(8)); break;
        }
        for (int k = 0; k < 8; ++k) lab::put32(tbl, 4 * k, c.rng.below(4) == 0 ? 0u : 1u + c.rng.below(5));
        const uint32_t a = c.rng.coin() ? (c.rng.u32() & ~0xFFu) : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00613280(self, nullptr, a); });
    }
}
