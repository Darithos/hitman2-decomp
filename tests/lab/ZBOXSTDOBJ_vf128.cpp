// Differential test: ZBOXSTDOBJ_vf128 (0x0046B210) against the original code. The function returns the dword global 0x00686938 (declared, randomised per case).
#include "lab.h"
#include "../../src/engine/ZBOXSTDOBJ_vf128.cpp"

LAB_TEST(0x0046B210, 6, ZBOXSTDOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046B210;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x00686938, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBOXSTDOBJ_vf128(self, nullptr); });
    }
}
