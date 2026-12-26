// Differential test: FUN_00614bc0 (0x00614BC0) against the original code (__thiscall, one stack argument, RET 4). Only AL of EAX is written (it ends as the low byte of the argument), so
// the original is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`); all 32 bits are compared. The old enable byte and the argument byte are driven through
// every 0 / non-zero combination (the argument's upper bytes are random: only the low byte is used).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00614bc0.cpp"

LAB_TEST(0x00614BC0, 49, FUN_00614bc0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00614BC0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) self[0x14] = 0;
        uint32_t a = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: a &= 0xFFFFFF00u; break;          // low byte 0, upper bytes non-zero
            case 1: a = 0; break;
            case 2: a = (a & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00614bc0(self, k, a); });
    }
}
