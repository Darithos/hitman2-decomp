// Differential test: FUN_005f9780 (0x005F9780, base constructor body) against the original code (__thiscall, no argument, plain RET; EAX = this in full).
#include "lab.h"
#include "../../src/engine/FUN_005f9780.cpp"

LAB_TEST(0x005F9780, 16, FUN_005f9780) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F9780;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9780(self, nullptr); });
    }
}
