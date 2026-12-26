// Differential test: FUN_0040aab0 (0x0040AAB0) against the original code (__thiscall, one argument, RET 4). One 0x40-byte object block filled with random bytes: the fields +4 (this), +8, +0xC (arg),
// +0x11, +0x15, +0x19 (byte), +0x1A are written and the rest must stay; EAX = this + 0x1A. (The original's compare of this+0x1A with the address of its stack argument is never equal: the store always runs.)
#include "lab.h"
#include "../../src/engine/FUN_0040aab0.cpp"

LAB_TEST(0x0040AAB0, 40, FUN_0040aab0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040AAB0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_0040aab0(self, nullptr, arg); });
    }
}
