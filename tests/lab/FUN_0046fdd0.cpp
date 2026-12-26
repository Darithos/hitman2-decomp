// Differential test: FUN_0046fdd0 (0x0046FDD0, __thiscall getter, plain RET) against the original code. EAX = the unaligned dword at this+0x39, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0046fdd0.cpp"

LAB_TEST(0x0046FDD0, 4, FUN_0046fdd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046FDD0;
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0046fdd0(self, nullptr); });
    }
}
