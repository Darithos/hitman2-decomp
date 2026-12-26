// Differential test: FUN_00415b10 (0x00415B10) against the original code: four dword stores at this+0x7A4..0x7B0 from the four stack arguments, EAX = third argument.
#include "lab.h"
#include "../../src/engine/FUN_00415b10.cpp"

LAB_TEST(0x00415B10, 43, FUN_00415b10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00415B10;
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::FUN_00415b10(self, nullptr, a1, a2, a3, a4); });
    }
}
