// Differential test: FUN_0059fa30 (0x0059FA30) against the original code. __thiscall, 2 stack arguments (RET 8): the output triple and the level subtracted from [this+0x37].
// Differences cover 0 (out = 1,1,1, EAX = out), 1, 2, 3, 31, 32, 33, 255, 256, 257 and negatives.
#include "lab.h"
#include "../../src/engine/FUN_0059fa30.cpp"

LAB_TEST(0x0059FA30, 59, FUN_0059fa30) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0059FA30;
    alignas(16) uint8_t self[0x60], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    static const uint32_t kD[] = {0u, 0u, 1u, 2u, 3u, 4u, 30u, 31u, 32u, 33u, 34u, 255u, 256u, 257u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x80000000u, 0x7FFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t d = c.rng.below(5) == 0 ? c.rng.u32() : kD[c.rng.below(sizeof kD / sizeof kD[0])];
        const uint32_t level = lab::get32(self, 0x37) - d;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, level); }, [&] { return h2::impl::FUN_0059fa30(self, nullptr, out, level); });
    }
}
