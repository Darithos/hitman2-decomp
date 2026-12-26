// Differential test: FUN_005dce40 (0x005DCE40, __thiscall, one stack argument, RET 4) against the original code: [this+0x3C] = a1, EAX = a1; every other byte stays.
#include "lab.h"
#include "../../src/engine/FUN_005dce40.cpp"

LAB_TEST(0x005DCE40, 10, FUN_005dce40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DCE40;
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dce40(self, nullptr, a1); });
    }
}
