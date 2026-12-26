// Differential test: FUN_005bdba0 (0x005BDBA0): this->0x54 -> +0x10 -> +8, each link and the last field tested for zero; EAX = 1 or 0 (full EAX compared). Every depth is cut short in turn.
#include "lab.h"
#include "../../src/engine/FUN_005bdba0.cpp"

LAB_TEST(0x005BDBA0, 30, FUN_005bdba0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDBA0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t a[0x40];
    alignas(16) uint8_t b[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0x54, a);
        lab::putp(a, 0x10, b);
        switch (c.rng.below(8)) {
            case 0: lab::put32(self, 0x54, 0); break;
            case 1: lab::put32(a, 0x10, 0); break;
            case 2: lab::put32(b, 0x8, 0); break;
            case 3: lab::put32(b, 0x8, 0x80000000u); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bdba0(self, nullptr); });
    }
}
