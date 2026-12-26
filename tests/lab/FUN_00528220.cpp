// Differential test: FUN_00528220 (0x00528220, constructor with one argument, thiscall RET 4) against the original: nine dword stores (the one at +0x20 twice), EAX = this (full EAX).
// Random block contents: untouched fields (+0xC, +0x24..) must stay, the others are overwritten.
#include "lab.h"
#include "../../src/engine/FUN_00528220.cpp"

LAB_TEST(0x00528220, 41, FUN_00528220) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00528220;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t owner = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_00528220(self, nullptr, owner); });
    }
}
