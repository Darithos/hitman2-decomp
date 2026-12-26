// Differential test: FUN_005b6b70 (0x005B6B70, setter of the unaligned dword at this+0x0D) against the original code. EAX = the argument (all 32 bits); the block post-state shows the
// store (and that no neighbouring byte changed).
#include "lab.h"
#include "../../src/engine/FUN_005b6b70.cpp"

LAB_TEST(0x005B6B70, 10, FUN_005b6b70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B6B70;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005b6b70(self, nullptr, v); });
    }
}
