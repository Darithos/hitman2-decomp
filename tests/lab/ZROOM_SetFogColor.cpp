// Differential test: ZROOM_SetFogColor (0x0044E480) against the original code: no calls, no globals. The colour is random with special patterns (0, 0xFFFFFFFF, single bytes); the unaligned dword
// stored at this+0x93 (red/blue swapped) and the returned EAX (= colour & 0xFF00FF00, NOT the stored value) are compared in full.
#include "lab.h"
#include "../../src/engine/ZROOM_SetFogColor.cpp"

LAB_TEST(0x0044E480, 41, ZROOM_SetFogColor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044E480;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kC[] = {0u, 0xFFFFFFFFu, 0x000000FFu, 0x0000FF00u, 0x00FF0000u, 0xFF000000u, 0x00FF00FFu, 0xFF00FF00u, 0x12345678u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t col = (c.rng.below(4) == 0) ? kC[c.rng.below(sizeof kC / sizeof kC[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, col); }, [&] { return h2::impl::ZROOM_SetFogColor(self, nullptr, col); });
    }
}
