// Differential test: FUN_004e9ef0 (0x004E9EF0): `mov eax,[0x0068BEA4] ; ret`. The global is declared (random input); the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_004e9ef0.cpp"

LAB_TEST(0x004E9EF0, 6, FUN_004e9ef0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E9EF0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068BEA4, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004e9ef0(self, nullptr); });
    }
}
