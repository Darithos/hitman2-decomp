// Differential test: FUN_005b97b0 (0x005B97B0, __thiscall, one stack argument, RET 4) against the original code: EAX = old [this+0x218], [this+0x218] = argument. The object is random
// bytes, the argument random; full EAX and the post-state of the object are compared.
#include "lab.h"
#include "../../src/engine/FUN_005b97b0.cpp"

LAB_TEST(0x005B97B0, 19, FUN_005b97b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B97B0;
    alignas(16) uint8_t self[0x240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005b97b0(self, nullptr, v); });
    }
}
