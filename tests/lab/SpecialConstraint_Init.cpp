// Differential test: SpecialConstraint_Init (0x004DF160, __thiscall, three stack arguments, RET 0xC) against the original code. EAX = the third argument (full EAX compared); three dwords written.
#include "lab.h"
#include "../../src/engine/SpecialConstraint_Init.cpp"

LAB_TEST(0x004DF160, 23, SpecialConstraint_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004DF160;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, p); }, [&] { return h2::impl::SpecialConstraint_Init(self, nullptr, a, b, p); });
    }
}
