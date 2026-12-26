// Differential test: FUN_005e79e0 (0x005E79E0, __thiscall, one argument, RET 4) against the original code: a record address from a 16-bit index with flag bit 0x4000 (bit set and clear driven
// about equally; the low 16 bits of the argument cover sign-extension of the movsx path and the wrap of the 16-bit `not`). Fields at the unaligned offsets +0x2A / +0x1E / +0x98.
#include "lab.h"
#include "../../src/engine/FUN_005e79e0.cpp"

LAB_TEST(0x005E79E0, 51, FUN_005e79e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E79E0;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: a = (a & ~0x4000u); break;
            case 1: a = (a | 0x4000u); break;
            case 2: a = 0x4000u | (a & 0x8000u); break;       // sign bit of the 16-bit index with the flag set
            case 3: a = 0; break;
            case 4: a = 0xFFFFFFFFu; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005e79e0(self, nullptr, a); });
    }
}
