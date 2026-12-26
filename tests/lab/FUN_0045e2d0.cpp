// Differential test: FUN_0045e2d0 (0x0045E2D0) against the original code (__thiscall, one stack argument, RET 4). [this] = a << 10, EAX = this (compared in full).
// Boundary values of the shifted argument: 0, 1, the largest value that does not lose bits (0x003FFFFF), the first that does (0x00400000), 0xFFFFFFFF.
#include "lab.h"
#include "../../src/engine/FUN_0045e2d0.cpp"

LAB_TEST(0x0045E2D0, 14, FUN_0045e2d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0045E2D0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kSpecial[] = {0u, 1u, 0x003FFFFFu, 0x00400000u, 0x80000000u, 0xFFFFFFFFu, 0x00200000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = (i % 4 == 0) ? kSpecial[c.rng.below(7)] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0045e2d0(self, nullptr, a); });
    }
}
