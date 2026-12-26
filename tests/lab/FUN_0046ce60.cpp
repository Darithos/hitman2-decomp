// Differential test: FUN_0046ce60 (0x0046CE60, __thiscall getter, no argument, plain RET): EAX = [this+8] - [this+4], all of EAX. Fields are random; equal values, a difference of exactly 1 and
// wrap-around (end < start) are driven explicitly.
#include "lab.h"
#include "../../src/engine/FUN_0046ce60.cpp"

LAB_TEST(0x0046CE60, 7, FUN_0046ce60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046CE60;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = lab::get32(self, 4);
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 8, a); break;
            case 1: lab::put32(self, 8, a + 1); break;
            case 2: lab::put32(self, 8, a - 1); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0046ce60(self, nullptr); });
    }
}
