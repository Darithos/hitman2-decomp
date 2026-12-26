// Differential test: ZHITMAN2_vf234 (0x0051F4E0) against the original code; the helper at 0x00470570 runs as original code in both versions.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf234.cpp"

LAB_TEST(0x0051F4E0, 116, ZHITMAN2_vf234) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0051F4E0;
    alignas(16) uint8_t self[0x10], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t m = c.rng.below(4);
        const uint32_t kind = (m == 0) ? 2u : (m == 1) ? 6u : (m == 2) ? c.rng.below(10) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, kind); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZHITMAN2_vf234(self, nullptr, out, kind); });
    }
}
