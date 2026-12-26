// Differential test: CHM2Slider_vf213 (0x00534490) against the original code.
#include "lab.h"
#include "../../src/ui/CHM2Slider_vf213.cpp"

LAB_TEST(0x00534490, 7, CHM2Slider_vf213) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534490;
    alignas(16) uint8_t self[0x130];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) lab::put32(self, 0xF9, 0);
        if (i % 7 == 1) lab::put32(self, 0xF9, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Slider_vf213(self, nullptr); });
    }
}
