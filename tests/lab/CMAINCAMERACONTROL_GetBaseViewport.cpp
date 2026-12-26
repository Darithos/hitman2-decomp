// Differential test: CMAINCAMERACONTROL_GetBaseViewport (0x004C7260, __thiscall, one stack argument, RET 4) against the original code: three integer dwords copied from
// this+0x78/+0x7C/+0x80 into the destination block; EAX = dst compared in full.
#include "lab.h"
#include "../../src/engine/CMAINCAMERACONTROL_GetBaseViewport.cpp"

LAB_TEST(0x004C7260, 27, CMAINCAMERACONTROL_GetBaseViewport) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C7260;
    alignas(16) uint8_t self[0x90], dst[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        if (c.rng.below(4) == 0) lab::put32(self, 0x78, 0xFFC00000u + (c.rng.u32() & 0x3FFFFF));   // NaN pattern: must be copied bit-exact
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst); }, [&] { return h2::impl::CMAINCAMERACONTROL_GetBaseViewport(self, nullptr, dst); });
    }
}
