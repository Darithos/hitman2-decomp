// Differential test: FUN_00414d30 (0x00414D30) against the original code. RET 8 (two ignored stack arguments): the LCG step on the dword at this+0x1948, EAX = (state >> 8) & 0x7FFF.
// The state is driven with boundary values (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, values whose product wraps / flips the sign) as well as random bits.
#include "lab.h"
#include "../../src/engine/FUN_00414d30.cpp"

LAB_TEST(0x00414D30, 30, FUN_00414d30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00414D30;
    alignas(16) uint8_t self[0x1960];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00010DCDu, 0x1u << 24, 0xFFFFFF00u, 0x7FFF00FFu, 0x0000FFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 3 == 0) lab::put32(self, 0x1948, special[(i / 3) % 10]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00414d30(self, nullptr, a1, a2); });
    }
}
