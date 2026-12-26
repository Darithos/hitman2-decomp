// Differential test: FUN_0042fd50 (0x0042FD50) against the original code (__thiscall, no argument, plain RET): this[0] = 0 and 13 dwords after it zeroed (`rep stosd`), EAX = this.
// A 0x50-byte random block: the bytes past +0x38 must stay untouched.
#include "lab.h"
#include "../../src/engine/FUN_0042fd50.cpp"

LAB_TEST(0x0042FD50, 25, FUN_0042fd50) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042FD50;
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042fd50(self, nullptr); });
    }
}
