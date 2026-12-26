// Differential test: FUN_005ef120 (0x005EF120) against the original code: `p=[this+0x4A04] ; if (!p) return 0 ; if (!a) return 0 ; t=[a+4] ; return t ? t + p : 0` (every path writes all
// of EAX). Each of the three null tests is driven (object pointer, argument, [a+4]); full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005ef120.cpp"

LAB_TEST(0x005EF120, 41, FUN_005ef120) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EF120;
    static alignas(16) uint8_t self[0x4A20];
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x49F0, 0x30);
        lab::fill(c.rng, arg, sizeof arg);
        const uint32_t sel = c.rng.below(6);
        if (sel == 0) lab::put32(self, 0x4A04, 0);
        if (sel == 1) lab::put32(arg, 4, 0);
        void* a = (sel == 2) ? nullptr : (void*)arg;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef120(self, nullptr, a); });
    }
}
