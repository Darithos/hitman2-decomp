// Differential test: ZBaseGeom_SetRadius (0x005BBCC0) against the original: raw dword stored at this+0x4C, flag 0x100000 ORed into this+0x3C, EAX = the argument.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_SetRadius.cpp"

LAB_TEST(0x005BBCC0, 17, ZBaseGeom_SetRadius) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BBCC0;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x3C, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 0x3C, 0xFFFFFFFFu);
        const uint32_t r = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, r); }, [&] { return h2::impl::ZBaseGeom_SetRadius(self, nullptr, r); });
    }
}
