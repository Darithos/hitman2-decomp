// Differential test: FUN_005c2be0 (0x005C2BE0, nine dwords of a matrix block reset, EAX = 0) against the original code. __thiscall, no argument; EAX = 0 compared in full; the 0x24-byte block is compared after
// the call (the bytes between and after the written dwords must stay untouched).
#include "lab.h"
#include "../../src/engine/FUN_005c2be0.cpp"

LAB_TEST(0x005C2BE0, 34, FUN_005c2be0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C2BE0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c2be0(self, nullptr); });
    }
}
