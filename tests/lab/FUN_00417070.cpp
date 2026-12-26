// Differential test: FUN_00417070 (0x00417070) against the original code (__thiscall, RET 4). The record address is this + i*5 + 0xD08 (32-bit wrap-around): half the cases use a
// small index i (0..50), the other half i = t * 0xCCCCCCCD (the inverse of 5 mod 2^32) for a byte offset t in 0..0xFF, so i has random upper bits (EAX = i & 0xFFFFFF00 is checked
// in all 32 bits) while the record still lands inside the test block. The record byte is random (bit 1 set about half the time: both paths). The whole block is compared.
#include "lab.h"
#include "../../src/engine/FUN_00417070.cpp"

LAB_TEST(0x00417070, 29, FUN_00417070) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00417070;
    alignas(16) uint8_t self[0xE10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t i;
        if (c.rng.below(2) == 0) i = c.rng.below(51);
        else i = c.rng.below(0x100) * 0xCCCCCCCDu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, i); }, [&] { return h2::impl::FUN_00417070(self, nullptr, i); });
    }
}
