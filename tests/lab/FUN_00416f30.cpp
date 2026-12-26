// Differential test: FUN_00416f30 (0x00416F30, __thiscall, no stack args, plain RET): table reset in a 0x1710-byte object. Pure memory work (two zero fills + two `or byte,0xC` loops), no calls,
// no globals. The block holds random bytes before; the full EAX (= this + 0x1708) and the post-state are compared. The tail of the block (past this+0x1708) is part of the compared block so an
// over-write by one record shows up.
#include "lab.h"
#include "../../src/engine/FUN_00416f30.cpp"

LAB_TEST(0x00416F30, 94, FUN_00416f30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00416F30;
    alignas(16) uint8_t self[0x1720];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00416f30(self, nullptr); });
    }
}
