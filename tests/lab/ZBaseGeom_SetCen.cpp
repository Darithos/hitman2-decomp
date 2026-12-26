// Differential test: ZBaseGeom_SetCen (0x005BBCE0) against the original: three raw dwords stored at this+0x30 / +0x38 / +0x34, flag 0x100000 ORed into this+0x3C, EAX = the third argument.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_SetCen.cpp"

LAB_TEST(0x005BBCE0, 31, ZBaseGeom_SetCen) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005BBCE0;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x3C, 0);                 // flag already clear / already set
        if (c.rng.below(4) == 0) lab::put32(self, 0x3C, 0xFFFFFFFFu);
        const uint32_t x = lab::specialF32(c.rng), y = lab::specialF32(c.rng), z = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x, y, z); }, [&] { return h2::impl::ZBaseGeom_SetCen(self, nullptr, x, y, z); });
    }
}
