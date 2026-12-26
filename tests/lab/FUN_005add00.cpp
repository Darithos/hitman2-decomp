// Differential test: FUN_005add00 (0x005ADD00) against the original code. __thiscall, no stack argument, plain RET; stores vtable 0x0065EF70 and two zeros; EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_005add00.cpp"

LAB_TEST(0x005ADD00, 17, FUN_005add00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ADD00;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005add00(self, nullptr); });
    }
}
