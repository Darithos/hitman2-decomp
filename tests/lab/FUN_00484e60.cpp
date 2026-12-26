// Differential test: FUN_00484e60 (0x00484E60, thiscall constructor, RET 0x14, five arguments) against the original. EAX = this (compared in full); the whole 0x30-byte object is compared
// afterwards (seven stores incl. the unaligned dword at +0x19 and the byte at +0x18 taken from the low byte of the fifth argument, whose upper bytes are random).
#include "lab.h"
#include "../../src/engine/FUN_00484e60.cpp"

LAB_TEST(0x00484E60, 54, FUN_00484e60) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00484E60;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::FUN_00484e60(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
