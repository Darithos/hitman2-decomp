// Differential test: FUN_0059cba0 (0x0059CBA0) against the original code. __thiscall, 2 stack arguments (RET 8); EAX = this. The source triple is read AFTER the three clears and
// the vtable store: sources overlapping the object (at +0, +4, +8, +0x10) show whether the order is kept.
#include "lab.h"
#include "../../src/engine/FUN_0059cba0.cpp"

LAB_TEST(0x0059CBA0, 57, FUN_0059cba0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x0059CBA0;
    alignas(16) uint8_t self[0x40], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint8_t* v = src;
        switch (c.rng.below(6)) {
            case 0: v = self; break;
            case 1: v = self + 4; break;
            case 2: v = self + 8; break;
            case 3: v = self + 0x10; break;
            default: break;
        }
        const uint32_t tag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v, tag); }, [&] { return h2::impl::FUN_0059cba0(self, nullptr, v, tag); });
    }
}
