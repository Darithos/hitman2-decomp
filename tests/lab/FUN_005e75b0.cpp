// Differential test: FUN_005e75b0 (0x005E75B0, __thiscall, no argument, plain RET) against the original code: `return [[this+0x84]+0x38] + [this+0x8C]`.
// `this+0x84` points at a second block (also at `this` itself in a quarter of the cases); EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005e75b0.cpp"

LAB_TEST(0x005E75B0, 16, FUN_005e75b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E75B0;
    alignas(16) uint8_t self[0xA0], seg[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(seg, sizeof seg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, seg, sizeof seg);
        lab::putp(self, 0x84, (c.rng.below(4) == 0) ? (void*)self : (void*)seg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e75b0(self, nullptr); });
    }
}
