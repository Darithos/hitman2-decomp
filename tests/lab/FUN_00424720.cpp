// Differential test: FUN_00424720 (0x00424720) against the original code (__thiscall, no argument, plain RET): this->0x10 = 0, this->0x04 = 0, EAX = this. No calls.
#include "lab.h"
#include "../../src/engine/FUN_00424720.cpp"

LAB_TEST(0x00424720, 11, FUN_00424720) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00424720;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00424720(self, nullptr); });
    }
}
