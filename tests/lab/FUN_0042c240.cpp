// Differential test: FUN_0042c240 (0x0042C240) against the original code (__thiscall, no argument, plain RET): vtable + zeroed fields of a 0x22-byte object, EAX = this.
// The object is a 0x40-byte random block so that bytes the function must NOT touch (+0x22 and after) are compared too.
#include "lab.h"
#include "../../src/engine/FUN_0042c240.cpp"

LAB_TEST(0x0042C240, 36, FUN_0042c240) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042C240;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0042c240(self, nullptr); });
    }
}
