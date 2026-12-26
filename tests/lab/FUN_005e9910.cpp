// Differential test: FUN_005e9910 (0x005E9910, __thiscall, no argument) against the original code: the MD5 state init (six stores) and EAX = 0 (all 32 bits compared). The whole block is
// random beforehand, so every store (and no other byte) must match.
#include "lab.h"
#include "../../src/engine/FUN_005e9910.cpp"

LAB_TEST(0x005E9910, 36, FUN_005e9910) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E9910;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e9910(self, nullptr); });
    }
}
