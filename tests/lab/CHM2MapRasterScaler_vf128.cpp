// Differential test: CHM2MapRasterScaler_vf128 (0x0053E9F0) against the original code. Global fixture: 0x0069199C (4 bytes, read only, randomised; boundary values in some cases).
#include "lab.h"
#include "../../src/ui/CHM2MapRasterScaler_vf128.cpp"

LAB_TEST(0x0053E9F0, 6, CHM2MapRasterScaler_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0053E9F0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0069199C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x0069199C, (i & 8) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2MapRasterScaler_vf128(self, nullptr); });
    }
}
