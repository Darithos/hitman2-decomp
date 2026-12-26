// Differential test: FUN_005dd810 (0x005DD810, __thiscall, one stack argument, RET 4): w = (uint16)[this+6] ; [this+6 (word)] = (arg & 0xF) | (w & 0xFFF0) ; EAX = w & 0xFFF0 (all of EAX: `xor eax,eax ;
// mov ax,[ecx+6]`). Only the low byte of the argument is read (the upper bits are random); neighbouring bytes of the header must be untouched.
#include "lab.h"
#include "../../src/engine/FUN_005dd810.cpp"

LAB_TEST(0x005DD810, 31, FUN_005dd810) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DD810;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.below(5) == 0 ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005dd810(self, nullptr, a); });
    }
}
