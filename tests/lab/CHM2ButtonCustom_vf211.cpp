// Differential test: CHM2ButtonCustom_vf211 (0x00534BE0) against the original code. Global fixture: 0x0069127C (4 bytes, read only, randomised; boundary values in some cases).
#include "lab.h"
#include "../../src/ui/CHM2ButtonCustom_vf211.cpp"

LAB_TEST(0x00534BE0, 6, CHM2ButtonCustom_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534BE0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0069127C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x0069127C, (i & 8) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2ButtonCustom_vf211(self, nullptr); });
    }
}
