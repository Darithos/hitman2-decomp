// Differential test: FUN_00503c40 (0x00503C40, thiscall, no stack argument, plain RET) against the original code. No call. The object gets two stores (this+0, this+4) and the global
// 0x006ABD20 (declared: randomised before each case, compared afterwards) gets a function pointer. EAX = this is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00503c40.cpp"

LAB_TEST(0x00503C40, 26, FUN_00503c40) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00503C40;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006ABD20, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00503c40(self, nullptr); });
    }
}
