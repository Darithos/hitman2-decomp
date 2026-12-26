// Differential test: FUN_0059c210 (0x0059C210) against the original code. __thiscall, 1 stack argument; nothing happens for 0; EAX = base + 0x91 (or 0).
#include "lab.h"
#include "../../src/engine/FUN_0059c210.cpp"

LAB_TEST(0x0059C210, 28, FUN_0059c210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0059C210;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: a = 0; break;
            case 1: a = 0xFFFFFF70u + c.rng.below(0x20); break;     // base + 0x91 wraps around
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0059c210(self, nullptr, a); });
    }
}
