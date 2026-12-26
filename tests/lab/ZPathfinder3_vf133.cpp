// Differential test: ZPathfinder3_vf133 (0x0059C060) against the original code.
#include "lab.h"
#include "../../src/engine/ZPathfinder3_vf133.cpp"

LAB_TEST(0x0059C060, 67, ZPathfinder3_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, const void*, const void*);
    const Fn original = (Fn)0x0059C060;
    alignas(16) uint8_t self[0x30], a[0x10], b[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        const uint32_t mode = c.rng.below(3);
        for (int k = 0; k < 3; ++k) {
            if (mode == 0) {                                       // small values: equalities with the bounds are common, and all six tests get reached
                lab::put32(self, 0x10 + 4 * k, (uint32_t)((int)c.rng.below(5) - 2));
                lab::put32(self, 0x04 + 4 * k, (uint32_t)((int)c.rng.below(5) - 2));
                lab::put32(a, 4 * k, (uint32_t)((int)c.rng.below(5) - 3));
                lab::put32(b, 4 * k, (uint32_t)((int)c.rng.below(5) - 1));
            } else if (mode == 1) {                                // box clearly inside the bounds for most axes
                lab::put32(self, 0x10 + 4 * k, 100);
                lab::put32(self, 0x04 + 4 * k, (uint32_t)-100);
                lab::put32(a, 4 * k, c.rng.coin() ? 50u : 150u);
                lab::put32(b, 4 * k, c.rng.coin() ? (uint32_t)-50 : (uint32_t)-150);
            }
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(self, a1, a2, a, b); }, [&] { return (uint32_t)h2::impl::ZPathfinder3_vf133(self, nullptr, a1, a2, a, b); });
    }
}
