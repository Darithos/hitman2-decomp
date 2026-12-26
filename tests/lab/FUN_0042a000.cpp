// Differential test: FUN_0042a000 (0x0042A000) against the original code. __thiscall getter, no stack argument, plain RET; EAX = the unaligned dword at this+0x1D in full.
#include "lab.h"
#include "../../src/engine/FUN_0042a000.cpp"

LAB_TEST(0x0042A000, 4, FUN_0042a000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042A000;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042a000(self, nullptr); });
    }
}
