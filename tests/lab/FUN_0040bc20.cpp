// Differential test: FUN_0040bc20 (0x0040BC20) against the original code. thiscall, no stack arguments. Full EAX compared (LEA result with AL replaced).
// The stack-slot equality skip (this+0x3D == &saved ECX) cannot be driven (a mock object never lies at the original's stack slot), see the source header.
#include "lab.h"
#include "../../src/engine/FUN_0040bc20.cpp"

LAB_TEST(0x0040BC20, 37, FUN_0040bc20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040BC20;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040bc20(self, nullptr); });
    }
}
