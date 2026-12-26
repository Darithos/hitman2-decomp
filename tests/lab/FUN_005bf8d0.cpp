// Differential test: FUN_005bf8d0 (0x005BF8D0): EAX = this->8 (full 32 bits compared).
#include "lab.h"
#include "../../src/engine/FUN_005bf8d0.cpp"

LAB_TEST(0x005BF8D0, 4, FUN_005bf8d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BF8D0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bf8d0(self, nullptr); });
    }
}
