// Differential test: CCLIPPLANES_Init (0x0042FD70) against the original code (__thiscall, no stack argument, plain RET). The original zeroes this+0 (dword) and this+4..+0x37 (13 dwords, rep stosd)
// and leaves EAX = 0 (xor eax,eax; nothing overwrites it). The block is bigger than the written region and filled with random bytes, so bytes before/after the 0x38-byte region must stay untouched
// (compared through the Scene), and the full EAX is compared.
#include "lab.h"
#include "../../src/engine/CCLIPPLANES_Init.cpp"

LAB_TEST(0x0042FD70, 23, CCLIPPLANES_Init) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042FD70;
    alignas(16) uint8_t blk[0x90];
    uint8_t* const self = blk + 0x10;                       // 0x10 random bytes before and 0x40 after the 0x38-byte region
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCLIPPLANES_Init(self, nullptr); });
    }
}
