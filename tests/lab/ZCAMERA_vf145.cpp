// Differential test: ZCAMERA_vf145 (0x00430030) against the original code.
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf145.cpp"

LAB_TEST(0x00430030, 56, ZCAMERA_vf145) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00430030;
    alignas(16) uint8_t self[0x20 + 4 * 16 + 0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x28, c.rng.below(12));                   // count 0 .. 11 (the array holds the dwords at +0x20 ..)
        for (int k = 0; k < 12; ++k) lab::put32(self, 0x20 + 4 * k, c.rng.below(5));
        lab::put32(self, 0x28, lab::get32(self, 0x28));            // keep +0x28 as written above (it overlaps array slot 2)
        const uint32_t value = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(6);
        lab::Both(c, sc, 0, [&] { return original(self, value); }, [&] { return (uint32_t)h2::impl::ZCAMERA_vf145(self, nullptr, value); }, 0xFF);
    }
}
