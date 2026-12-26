// Differential test: FUN_005b7160 (0x005B7160, __thiscall, one argument, RET 4) against the original code. EAX = 1 when the argument equals this+4 (and 0 otherwise), in all 32 bits.
// The argument is set to this+4 about half of the time, to this+3 / this+5 / this and to random values otherwise.
#include "lab.h"
#include "../../src/engine/FUN_005b7160.cpp"

LAB_TEST(0x005B7160, 17, FUN_005b7160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B7160;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t base = (uint32_t)(uintptr_t)self;
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: case 1: a1 = base + 4; break;
            case 2: a1 = base + 3; break;
            case 3: a1 = base + 5; break;
            case 4: a1 = base; break;
            default: a1 = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b7160(self, nullptr, a1); });
    }
}
