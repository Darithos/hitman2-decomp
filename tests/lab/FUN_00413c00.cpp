// Differential test: FUN_00413c00 (0x00413C00) against the original code. Getter: EAX = the full dword at this+0x1934.
#include "lab.h"
#include "../../src/engine/FUN_00413c00.cpp"

LAB_TEST(0x00413C00, 7, FUN_00413c00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00413C00;
    alignas(16) uint8_t self[0x1940];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00413c00(self, nullptr); });
    }
}
