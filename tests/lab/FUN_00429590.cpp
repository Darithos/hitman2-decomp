// Differential test: FUN_00429590 (0x00429590, __thiscall(rec), RET 4): rec 0 (the `xor ax,ax` path), rec above / below / equal to the unaligned base dword at this+0x51
// (positive and negative differences: the SAR must be arithmetic), random values. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00429590.cpp"

LAB_TEST(0x00429590, 24, FUN_00429590) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00429590;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t base = lab::get32(self, 0x51);
        uint32_t rec;
        switch (c.rng.below(5)) {
            case 0: rec = 0u; break;
            case 1: rec = base + 32u * c.rng.below(200) + c.rng.below(32); break;
            case 2: rec = base - 32u * c.rng.below(200) - c.rng.below(32); break;
            case 3: rec = base; break;
            default: rec = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec); }, [&] { return h2::impl::FUN_00429590(self, nullptr, rec); });
    }
}
