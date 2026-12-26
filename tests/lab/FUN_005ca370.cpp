// Differential test: FUN_005ca370 (0x005CA370) against the original code (__thiscall, two stack arguments, RET 8): EAX = *(uint32_t*)([a+0x80] + b*4 + 4 + [this+0xC]) + [this+0xC].
// `a` holds a pointer to a data block at +0x80, b is a small index, [this+0xC] a small offset; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca370.cpp"

LAB_TEST(0x005CA370, 29, FUN_005ca370) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005CA370;
    alignas(16) uint8_t self[0x20], arg[0x100], data[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(data, sizeof data);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(arg, 0x80, data + c.rng.below(0x40));
        lab::put32(self, 0xC, c.rng.below(0x100));
        const uint32_t b = c.rng.below(0x80);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg, b); }, [&] { return h2::impl::FUN_005ca370(self, nullptr, arg, b); });
    }
}
