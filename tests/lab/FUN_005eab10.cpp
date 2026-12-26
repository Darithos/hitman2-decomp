// Differential test: FUN_005eab10 (0x005EAB10, __thiscall, one ignored argument, RET 4) against the original code: zero three dwords at this+0/4/8 and return this (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_005eab10.cpp"

LAB_TEST(0x005EAB10, 15, FUN_005eab10) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EAB10;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005eab10(self, nullptr, a); });
    }
}
