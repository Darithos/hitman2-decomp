// Differential test: CSniperAim_Command (0x00502350, thiscall, RET 8) against the original code. No call. The 16-bit compare of the command with the word at this+0x83 is driven equal,
// equal only in the low word (high bits random), and different in one bit; the value is driven 0 / non-zero (including values whose low bytes are zero). EAX (always 0) and the object
// (byte this+0x72) are compared.
#include "lab.h"
#include "../../src/game/CSniperAim_Command.cpp"

LAB_TEST(0x00502350, 31, CSniperAim_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00502350;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint16_t w = static_cast<uint16_t>(lab::get32(self, 0x83));
        uint32_t cmd = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: cmd = w; break;                                                  // equal, high bits zero
            case 1: cmd = (cmd & 0xFFFF0000u) | w; break;                            // equal low word, random high word
            case 2: cmd = static_cast<uint32_t>(w ^ (1u << c.rng.below(16))); break;  // one bit apart
            default: break;                                                          // random
        }
        uint32_t val = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: val = 0; break;
            case 1: val = 1u << c.rng.below(32); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, val); }, [&] { return h2::impl::CSniperAim_Command(self, nullptr, cmd, val); });
    }
}
