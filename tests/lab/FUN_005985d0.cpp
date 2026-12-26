// Differential test: FUN_005985d0 (0x005985D0, one stack argument, RET 4) against the original code: this[0xC] = a1 ; this[0x18] = this[0x1C] = this[0x14] = 0 ; EAX = 0 (`xor eax,eax`,
// the full EAX: compared as uint32).
#include "lab.h"
#include "../../src/engine/FUN_005985d0.cpp"

LAB_TEST(0x005985D0, 21, FUN_005985d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005985D0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005985d0(self, nullptr, a1); });
    }
}
