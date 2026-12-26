// Differential test: ZPlayer_vf340 (0x0045C140) against the original code. No calls. `rep stosd` x77 clears this+0x444..0x578, then ++dword[this+0xB22] (unaligned, with
// carries across all four bytes) and byte[this+0xB0F] = 0. EAX is exactly 0 (xor eax,eax). The whole block is compared, so a stray byte before/after the cleared range shows.
#include "lab.h"
#include "../../src/player/ZPlayer_vf340.cpp"

LAB_TEST(0x0045C140, 33, ZPlayer_vf340) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045C140;
    alignas(16) uint8_t self[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t counters[] = {0u, 1u, 0xFFu, 0xFFFFu, 0xFFFFFFu, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0xFF00FFFFu, 0x00FFFFFFu, 0xFFFFFF00u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self, 0xB22, counters[c.rng.u32() % (sizeof counters / sizeof counters[0])]);
        if (c.rng.coin()) self[0xB0F] = 0;                                              // already zero / non-zero
        if ((i & 7) == 0) memset(self + 0x440, 0, 0x140);                               // region already zero
        lab::Both(c, sc, 1u, [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf340(self, nullptr); });
    }
}
