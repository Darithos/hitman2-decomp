// Differential test: FUN_00596e90 (0x00596E90) against the original code. __thiscall, no stack argument, plain RET; no calls, no globals. Pure field initialiser (many unaligned dword stores
// at +0x35, +0x39, +0x3D, +0x45, +0x4A, +0x4F, +0x53, +0x5B, +0x5F, +0x67); EAX = this in full; every written byte is compared against the original's.
#include "lab.h"
#include "../../src/engine/FUN_00596e90.cpp"

LAB_TEST(0x00596E90, 90, FUN_00596e90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00596E90;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00596e90(self, nullptr); });
    }
}
