// Differential test: FUN_004295b0 (0x004295B0) against the original code (__thiscall, RET 4). The argument dword is random in its upper half (only the low word is read); the low
// word is 0 one time in four (the `xor eax,eax` path), else random or small. [this+0x51] (unaligned base pointer, only used in arithmetic) is random. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_004295b0.cpp"

LAB_TEST(0x004295B0, 31, FUN_004295b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004295B0;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        const uint32_t m = c.rng.below(4);
        if (m == 0) a &= 0xFFFF0000u;
        else if (m == 1) a = (a & 0xFFFF0000u) | (c.rng.below(3) + 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004295b0(self, nullptr, a); });
    }
}
