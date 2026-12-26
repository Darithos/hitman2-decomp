// Differential test: FUN_00410ca0 (0x00410CA0) against the original code. Returns the .rdata float at 0x0063B7F0 in ST0 (compared as a float; the lab also checks that the
// x87 stack is left balanced like the original's).
#include "lab.h"
#include "../../src/engine/FUN_00410ca0.cpp"

LAB_TEST(0x00410CA0, 9, FUN_00410ca0) {
    typedef float(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00410CA0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00410ca0(self, nullptr, a); });
    }
}
