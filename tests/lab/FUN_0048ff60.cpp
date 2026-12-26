// Differential test: FUN_0048ff60 (0x0048FF60) against the original code: `mov eax,[0x006885C8] ; ret`. Global fixture: 0x006885C8 (returned as is).
#include "lab.h"
#include "../../src/engine/FUN_0048ff60.cpp"

LAB_TEST(0x0048FF60, 6, FUN_0048ff60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0048FF60;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006885C8);                                         // the global the function returns
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x006885C8, 0);          // the zero case
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048ff60(self, nullptr); });
    }
}
