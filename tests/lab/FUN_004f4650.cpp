// Differential test: FUN_004f4650 (0x004F4650) against the original code. Global fixture: 0x0068C5EC (a dword returned as is; random each iteration, plus 0).
#include "lab.h"
#include "../../src/engine/FUN_004f4650.cpp"

LAB_TEST(0x004F4650, 6, FUN_004f4650) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F4650;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068C5EC);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x0068C5EC, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004f4650(self, nullptr); });
    }
}
