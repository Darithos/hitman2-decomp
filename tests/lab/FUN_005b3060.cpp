// Differential test: FUN_005b3060 (0x005B3060) against the original code. __thiscall getter, no argument, plain RET; EAX = the dword at +0, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b3060.cpp"

LAB_TEST(0x005B3060, 3, FUN_005b3060) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B3060;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b3060(self, nullptr); });
    }
}
