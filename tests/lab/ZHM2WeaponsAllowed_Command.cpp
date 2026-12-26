// Differential test: ZHM2WeaponsAllowed_Command (0x004D6B80) against the original code. __thiscall, RET 8, EAX = 0 always (full EAX compared). The global word 0x006AE89C (declared) is read
// once; the low word of the command is made equal to it in about half of the cases (the high word of the command slot is random: the original ignores it). The output dword written through
// the second argument is compared in the post-state; the write is also driven aliasing the source field (out == this+0x72).
#include "lab.h"
#include "../../src/weapons/ZHM2WeaponsAllowed_Command.cpp"

LAB_TEST(0x004D6B80, 28, ZHM2WeaponsAllowed_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D6B80;
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.global(0x006AE89C, 2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        sc.randomizeGlobals(c.rng);
        uint32_t cmd = c.rng.u32();
        const uint16_t g = sc.getG<uint16_t>(0x006AE89C);
        switch (c.rng.below(4)) {
            case 0: cmd = (cmd & 0xFFFF0000u) | g; break;                                        // equal low word
            case 1: cmd = (cmd & 0xFFFF0000u) | static_cast<uint16_t>(g ^ (1u << c.rng.below(16))); break;   // one bit off
            case 2: cmd = (cmd & 0xFFFF0000u) | g; break;
            default: break;
        }
        void* const dst = (c.rng.below(5) == 0) ? static_cast<void*>(self + 0x72) : static_cast<void*>(out);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, dst); }, [&] { return h2::impl::ZHM2WeaponsAllowed_Command(self, nullptr, cmd, dst); });
    }
}
