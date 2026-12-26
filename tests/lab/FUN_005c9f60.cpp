// Differential test: FUN_005c9f60 (0x005C9F60) against the original code (__thiscall, no stack argument, plain RET). The tag bits (31:30) of the header word at +4 are driven through all four
// values (0 and the three tagged ones), the low bits / [this+8] are random (also 0 / 8 / equal-to-header boundaries); the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005c9f60.cpp"

LAB_TEST(0x005C9F60, 50, FUN_005c9f60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C9F60;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t tags[4] = {0u, 0x40000000u, 0x80000000u, 0xC0000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t h = (lab::get32(self, 4) & 0x3FFFFFFFu) | tags[c.rng.below(4)];
        if (c.rng.below(8) == 0) h = (h & 0xC0000000u) | (c.rng.below(2) ? 8u : 0u);
        lab::put32(self, 4, h);
        if (c.rng.below(8) == 0) lab::put32(self, 8, h & 0x3FFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c9f60(self, nullptr); });
    }
}
