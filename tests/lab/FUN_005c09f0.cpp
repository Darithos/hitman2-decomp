// Differential test: FUN_005c09f0 (0x005C09F0): this->0 = v, EAX = this (full 32 bits compared).
#include "lab.h"
#include "../../src/engine/FUN_005c09f0.cpp"

LAB_TEST(0x005C09F0, 11, FUN_005c09f0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C09F0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i & 7) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005c09f0(self, nullptr, v); });
    }
}
