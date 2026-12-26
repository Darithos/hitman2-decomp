// Differential test: FUN_005dd8e0 (0x005DD8E0, __thiscall, no stack argument, plain RET): EAX = [[this+0x84]+0x3C] + [this+0x8C] (32-bit wrap-around; two dependent loads, nothing written).
// The object behind this+0x84 is a mock block; random values including large ones so the addition wraps.
#include "lab.h"
#include "../../src/engine/FUN_005dd8e0.cpp"

LAB_TEST(0x005DD8E0, 16, FUN_005dd8e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD8E0;
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x84, obj);
        if (c.rng.below(4) == 0) lab::put32(self, 0x8C, 0u - lab::get32(obj, 0x3C));         // the sum is exactly 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd8e0(self, nullptr); });
    }
}
