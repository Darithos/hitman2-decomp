// Differential test: FUN_0059b060 (0x0059B060, thiscall, plain RET) against the original code. No calls, no globals: random block, post-state compared byte for byte, EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_0059b060.cpp"

LAB_TEST(0x0059B060, 119, FUN_0059b060) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0059B060;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0059b060(self, nullptr); });
    }
}
