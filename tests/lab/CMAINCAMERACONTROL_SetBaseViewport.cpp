// Differential test: CMAINCAMERACONTROL_SetBaseViewport (0x004C7240, __thiscall, one stack argument, RET 4) against the original code: three integer dwords copied from the source
// vector into this+0x78/+0x7C/+0x80; EAX = src[2] compared in full. The source is a separate block (random bytes, incl. NaN/denormal patterns: no x87 involved).
#include "lab.h"
#include "../../src/engine/CMAINCAMERACONTROL_SetBaseViewport.cpp"

LAB_TEST(0x004C7240, 27, CMAINCAMERACONTROL_SetBaseViewport) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004C7240;
    alignas(16) uint8_t self[0x90], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        if (c.rng.below(4) == 0) lab::put32(src, 0, 0x7FC00000u + (c.rng.u32() & 0x3FFFFF));   // NaN pattern: must be copied bit-exact
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::CMAINCAMERACONTROL_SetBaseViewport(self, nullptr, src); });
    }
}
