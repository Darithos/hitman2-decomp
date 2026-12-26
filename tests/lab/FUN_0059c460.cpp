// Differential test: FUN_0059c460 (0x0059C460, thiscall, plain RET) against the original code. No calls, no globals. self+0 points at a second block whose +0x37 holds the level n; self+0x12
// holds m; boundary values m = n, n-1, n-2, n-3 (and beyond, below, random) drive every branch; EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_0059c460.cpp"

LAB_TEST(0x0059C460, 100, FUN_0059c460) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0059C460;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, obj);
        const uint32_t n = c.rng.below(40);
        lab::put32(obj, 0x37, n);
        static const int32_t dm[] = {0, 1, 2, 3, 4, -1, 5, 31, 32, 33};
        uint32_t m = n - (uint32_t)dm[c.rng.below(10)];
        const uint32_t k = c.rng.below(8);
        if (k == 0) m = c.rng.u32();
        if (k == 1) m = n + 1 + c.rng.below(3);
        lab::put32(self, 0x12, m);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0059c460(self, nullptr); });
    }
}
