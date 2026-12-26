// Differential test: FUN_005d5ea0 (0x005D5EA0, __thiscall, one argument, RET 4) against the original code. a1 is driven through 0, 1 and other values (2, 0xFFFFFFFF, random); the object at
// [this+0xc] is a block of 0xB0 bytes filled with random non-zero-ish bytes (fields +0xA0 / +0xA4 are cleared). The full EAX is compared: 0 for a1 = 0, the object POINTER for a1 = 1, a1 - 1
// otherwise. The original never reads EAX before writing it, so no entry EAX is needed.
#include "lab.h"
#include "../../src/engine/FUN_005d5ea0.cpp"

LAB_TEST(0x005D5EA0, 37, FUN_005d5ea0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D5EA0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::put32(obj, 0xA0, c.rng.u32() | 0x01010101u);        // make a missed clear visible
        lab::put32(obj, 0xA4, c.rng.u32() | 0x01010101u);
        lab::putp(self, 0xC, obj);
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = 0; break;
            case 1: a1 = 1; break;
            case 2: a1 = 2; break;
            case 3: a1 = 0xFFFFFFFFu; break;
            default: a1 = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005d5ea0(self, nullptr, a1); });
    }
}
