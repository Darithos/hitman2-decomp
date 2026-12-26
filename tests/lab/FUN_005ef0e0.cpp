// Differential test: FUN_005ef0e0 (0x005EF0E0) against the original code: `p=[this+0x4A04] ; return !p ? 0 : !a ? 0 : p + a` (every path writes all of EAX). The null object pointer,
// a == 0 and the add (incl. wrap-around) are driven; full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005ef0e0.cpp"

LAB_TEST(0x005EF0E0, 31, FUN_005ef0e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EF0E0;
    static alignas(16) uint8_t self[0x4A20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x49F0, 0x30);
        const uint32_t sel = c.rng.below(6);
        if (sel == 0) lab::put32(self, 0x4A04, 0);
        uint32_t a = c.rng.u32();
        if (sel == 1) a = 0;
        if (sel == 2) a = 0xFFFFFFFFu;
        if (sel == 3) a = c.rng.below(0x100);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef0e0(self, nullptr, a); });
    }
}
