// Differential test: FUN_00598240 (0x00598240, one stack argument, RET 4) against the original code: out[0] = this[0] ; out[4] = this[0x4D] ; out[8] = this[8] ; EAX = out. `this` and `out`
// live in ONE arena block at random relative offsets (the output buffer before, inside or after the source fields: overlapping copies check the access order) as well as apart.
#include "lab.h"
#include "../../src/engine/FUN_00598240.cpp"

LAB_TEST(0x00598240, 23, FUN_00598240) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00598240;
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* self = arena + 0x20;
        uint8_t* out;
        switch (c.rng.below(5)) {
            case 0: out = self; break;
            case 1: out = self + (int)c.rng.below(25) - 12; break;                // around this[0..8]
            case 2: out = self + 0x4d + (int)c.rng.below(9) - 4; break;           // around this[0x4D]
            case 3: out = self + 4; break;
            default: out = arena + c.rng.below(0x60); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_00598240(self, nullptr, out); });
    }
}
