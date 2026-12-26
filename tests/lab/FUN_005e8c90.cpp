// Differential test: FUN_005e8c90 (0x005E8C90, __thiscall, no argument, plain RET) against the original code: `return [this+0x94]` (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_005e8c90.cpp"

LAB_TEST(0x005E8C90, 7, FUN_005e8c90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E8C90;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e8c90(self, nullptr); });
    }
}
