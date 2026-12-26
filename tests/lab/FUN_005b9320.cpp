// Differential test: FUN_005b9320 (0x005B9320, __thiscall, three stack arguments base/size/cap, RET 0xC) against the original code. No calls, no globals. Pure field arithmetic on the
// object (0x100-byte block) and a store through the table pointer this[0] = base (a separate 0x40-byte block, or null, or INSIDE the object so that the original's order of stores and
// re-reads matters). cap is 0 (the table-full test fails: nothing appended), 1.., or random; size random. EAX = this, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b9320.cpp"

LAB_TEST(0x005B9320, 148, FUN_005b9320) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B9320;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        uint32_t base;
        switch (c.rng.below(6)) {
            case 0: base = 0; break;
            case 1: base = (uint32_t)(uintptr_t)self + 4 * c.rng.below(40); break;      // inside the object (aliasing)
            case 2: base = (uint32_t)(uintptr_t)blk + 4 * c.rng.below(6); break;
            case 3: base = (uint32_t)(uintptr_t)blk; break;
            default: base = (uint32_t)(uintptr_t)blk + 8 * c.rng.below(4); break;
        }
        uint32_t cap;
        switch (c.rng.below(5)) {
            case 0: cap = 0; break;
            case 1: cap = 1; break;
            case 2: cap = c.rng.below(4); break;
            case 3: cap = c.rng.u32(); break;
            default: cap = 1 + c.rng.below(100); break;
        }
        const uint32_t size = c.rng.coin() ? c.rng.u32() : c.rng.below(0x10000);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, base, size, cap); }, [&] { return h2::impl::FUN_005b9320(self, nullptr, base, size, cap); });
    }
}
