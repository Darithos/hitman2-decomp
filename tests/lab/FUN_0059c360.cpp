// Differential test: FUN_0059c360 (0x0059C360) against the original code. __thiscall, 2 stack arguments (RET 8); stores vtable 0x0065E8CC + the arguments; EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_0059c360.cpp"

LAB_TEST(0x0059C360, 25, FUN_0059c360) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059C360;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_0059c360(self, nullptr, a, b); });
    }
}
