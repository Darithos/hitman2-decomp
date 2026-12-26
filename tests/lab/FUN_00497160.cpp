// Differential test: FUN_00497160 (0x00497160, RET 8) against the original code. The key's low word is compared with the word at this+0x72: equal about a third of the time (boundary:
// the key's HIGH word is random, so a 32-bit compare would mismatch), one bit off otherwise. The output byte block is compared after each case (written only on the equal path).
#include "lab.h"
#include "../../src/engine/FUN_00497160.cpp"

LAB_TEST(0x00497160, 25, FUN_00497160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00497160;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t w = lab::get32(self, 0x72) & 0xFFFFu;
        uint32_t key = c.rng.u32();
        switch (i % 3) {
            case 0: key = (key & 0xFFFF0000u) | w; break;                    // equal low word
            case 1: key = (key & 0xFFFF0000u) | (w ^ (1u << (c.rng.u32() % 16))); break;   // one bit off
            default: break;                                                  // random
        }
        const size_t o = c.rng.u32() % 8;                                    // out at varying offsets inside its block
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, out + o); }, [&] { return h2::impl::FUN_00497160(self, nullptr, key, out + o); });
    }
}
