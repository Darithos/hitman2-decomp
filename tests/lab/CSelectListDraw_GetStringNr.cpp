// Differential test: CSelectListDraw_GetStringNr (0x0055C450) against the original code. The entry count [this+0x96] is driven to 0 (the empty-string address 0x006A537C comes back) and to
// non-zero; the index is random, small, large, and (with an object address chosen so that this+0x9A is a multiple of 8) the value that makes the 32-bit address arithmetic wrap to exactly 0
// (the second `jz`: the same empty-string result). Full EAX compared.
#include "lab.h"
#include "../../src/engine/CSelectListDraw_GetStringNr.cpp"

LAB_TEST(0x0055C450, 42, CSelectListDraw_GetStringNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0055C450;
    alignas(16) static uint8_t block[0x300];
    lab::Scene sc;
    sc.add(block, sizeof block);
    // an object address with (addr + 0x9A) % 8 == 0, inside the block
    uint8_t* self = block;
    while ((((uintptr_t)self + 0x9A) & 7u) != 0) ++self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, block, sizeof block);
        const uint32_t k = c.rng.below(8);
        if (k == 0) lab::put32(self, 0x96, 0);
        uint32_t idx;
        switch (c.rng.below(5)) {
            case 0: idx = 0; break;
            case 1: idx = c.rng.below(8); break;
            case 2: idx = c.rng.u32(); break;
            case 3: {                                              // this + idx*72 + 0x9A == 0 (mod 2^32): idx*9 = t/8, idx = (t/8) * inverse(9)
                const uint32_t t = 0u - ((uint32_t)(uintptr_t)self + 0x9Au);
                idx = (t >> 3) * 0x38E38E39u;
                if (lab::get32(self, 0x96) == 0) lab::put32(self, 0x96, 1 + c.rng.below(5));
                break;
            }
            default: idx = 0xFFFFFFFFu; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::CSelectListDraw_GetStringNr(self, nullptr, idx); });
    }
}
