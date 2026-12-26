// Differential test: FUN_005ba940 (0x005BA940): linear search of v in the first n dwords of this (n = the byte at this+0x1C, 0..255). The full EAX (0 or 1) is compared.
// Random n (0, small, the whole 255 range), v taken from the table (hit at a random index, the last one, the first one) or random (miss); small-value tables make duplicates.
#include "lab.h"
#include "../../src/engine/FUN_005ba940.cpp"

LAB_TEST(0x005BA940, 38, FUN_005ba940) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BA940;
    alignas(16) uint8_t self[0x420];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n = 0;
        switch (c.rng.below(5)) {
            case 0: n = 0; break;
            case 1: n = 1 + c.rng.below(8); break;
            case 2: n = 255; break;
            case 3: n = c.rng.below(256); break;
            default: n = 1 + c.rng.below(20); break;
        }
        lab::put32(self, 0x1C, (lab::get32(self, 0x1C) & 0xFFFFFF00u) | n);
        if (c.rng.below(3) == 0) for (uint32_t k = 0; k < 40; ++k) lab::put32(self, 4 * k, c.rng.below(6));
        const uint32_t nn = lab::get32(self, 0x1C) & 0xFF;               // the count byte can be overwritten by the small-value fill: read it back
        uint32_t v = c.rng.u32();
        if (nn != 0) {
            switch (c.rng.below(5)) {
                case 0: v = lab::get32(self, 4 * (nn - 1)); break;
                case 1: v = lab::get32(self, 0); break;
                case 2: v = lab::get32(self, 4 * c.rng.below(nn)); break;
                case 3: v = c.rng.below(6); break;
                default: break;
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005ba940(self, nullptr, v); });
    }
}
