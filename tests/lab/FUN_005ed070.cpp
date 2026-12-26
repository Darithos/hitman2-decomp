// Differential test: FUN_005ed070 (0x005ED070, constructor of the class with vtable 0x006617F8) against the original code. No calls, no globals: random object memory, the post-state of the
// whole block (vtable, the unaligned dwords at +0x0D/+0x11/+0x15, +0x2307, +0x2308) and the full EAX (= this) are compared.
#include "lab.h"
#include "../../src/engine/FUN_005ed070.cpp"

LAB_TEST(0x005ED070, 36, FUN_005ed070) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ED070;
    alignas(16) uint8_t self[0x2400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed070(self, nullptr); });
    }
}
