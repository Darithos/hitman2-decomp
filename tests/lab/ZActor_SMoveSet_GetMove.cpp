// Differential test: ZActor_SMoveSet_GetMove (0x00463580, __thiscall, one stack argument, RET 4) against the original code: p = this + idx*8 + 4, EAX = p when [p] != 0 else 0 (all of EAX,
// compared in full). The index is driven over the valid entries and also with high bits set (idx*8 wraps in 32 bits like the original's `lea`), the entry's first dword is zero about half
// of the time and sometimes only its low byte / high byte is non-zero.
#include "lab.h"
#include "../../src/player/ZActor_SMoveSet_GetMove.cpp"

LAB_TEST(0x00463580, 19, ZActor_SMoveSet_GetMove) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00463580;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.below(8);
        const uint32_t idx = k | ((c.rng.below(3) == 0) ? (c.rng.below(8) << 29) : 0u);       // idx*8 mod 2^32 == k*8
        const uint32_t off = 4 + 8 * k;
        switch (c.rng.below(5)) {
            case 0: case 1: lab::put32(self, off, 0); break;
            case 2: lab::put32(self, off, 0x00000100u); break;                  // only a byte above the low one
            case 3: lab::put32(self, off, 0x80000000u); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::ZActor_SMoveSet_GetMove(self, nullptr, idx); });
    }
}
