// Differential test: FUN_0041bd60 (0x0041BD60) against the original code (__thiscall, no argument, plain RET): this->0xA04 = 0, this->0xA0C = 0, EAX = 0 (full). No calls.
#include "lab.h"
#include "../../src/engine/FUN_0041bd60.cpp"

LAB_TEST(0x0041BD60, 15, FUN_0041bd60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041BD60;
    alignas(16) uint8_t self[0xB00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041bd60(self, nullptr); });
    }
}
