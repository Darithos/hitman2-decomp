// Differential test: CHM2Slider_vf214 (0x00534300) against the original code.
// `this` is never dereferenced: random ECX values (including wrap-around) are used, full EAX compared.
#include "lab.h"
#include "../../src/ui/CHM2Slider_vf214.cpp"

LAB_TEST(0x00534300, 7, CHM2Slider_vf214) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534300;
    alignas(16) uint8_t blk[16];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint32_t v = c.rng.u32();
        if (i % 11 == 0) v = c.rng.below(0x400);                      // wraps below zero
        if (i % 11 == 1) v = 0xFFFFFF00u + c.rng.below(0x100);
        void* const self = (void*)(uintptr_t)v;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Slider_vf214(self, nullptr); });
    }
}
