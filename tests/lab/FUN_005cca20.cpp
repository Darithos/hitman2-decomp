// Differential test: FUN_005cca20 (0x005CCA20) against the original code (__thiscall, no stack argument, plain RET): constructor of the tree container: vtable 0x0065F6C8 at +0, the
// fields +0x04 / +0x08 = this+0xC (the embedded sentinel), +0x0C / +0x10 / +0x14 / +0x18 = 0 and the byte +0x1C = 0 (the neighbouring bytes must survive). EAX = this, compared in full;
// the whole block is compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005cca20.cpp"

LAB_TEST(0x005CCA20, 34, FUN_005cca20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005CCA20;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005cca20(self, nullptr); });
    }
}
