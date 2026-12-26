// Differential test: FUN_00414d10 (0x00414D10) against the original code. RET 12 (three stack arguments, only the first is used): [this+0x1958] = 1 (byte), [this+0x1948] = a1,
// EAX = a1.
#include "lab.h"
#include "../../src/engine/FUN_00414d10.cpp"

LAB_TEST(0x00414D10, 20, FUN_00414d10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00414D10;
    alignas(16) uint8_t self[0x1960];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_00414d10(self, nullptr, a1, a2, a3); });
    }
}
