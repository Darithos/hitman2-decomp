// Differential test: FUN_0059c410 (0x0059C410) against the original code. __thiscall, 3 stack arguments (p, a2, a3), RET 12; EAX = (p & 0xFFFF0000) | (a2 & 0xFFFF) (partial writes of AX).
// No calls, no globals. The source is a separate mock block (the source/this overlap case of the original is not driven).
#include "lab.h"
#include "../../src/engine/FUN_0059c410.cpp"

LAB_TEST(0x0059C410, 72, FUN_0059c410) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059C410;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src, a2, a3); }, [&] { return h2::impl::FUN_0059c410(self, nullptr, src, a2, a3); });
    }
}
