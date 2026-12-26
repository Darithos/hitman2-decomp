// Differential test: FUN_005e5a80 (0x005E5A80) against the original code (__thiscall, no argument, plain RET): dword arithmetic on random fields (wrap-around included). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e5a80.cpp"

LAB_TEST(0x005E5A80, 29, FUN_005e5a80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E5A80;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(5) == 0) for (int k = 0; k < 11; ++k) lab::put32(self, 4u * k, c.rng.below(4) == 0 ? 0xFFFFFFFFu : c.rng.below(64));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e5a80(self, nullptr); });
    }
}
