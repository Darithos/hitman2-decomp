// Differential test: DBLK_GetType (0x005BF8E0, __thiscall, no argument, plain RET). Drives the empty block ([this+4] == 0), a type byte of 0xFF, and other type bytes (with and without bits 6/7).
// EAX is compared in FULL: bits 8..31 are those of the data pointer [this+8] (only AL is written by the original). The data block is a mock block at a random odd address inside an arena
// so that the low byte of the pointer varies.
#include "lab.h"
#include "../../src/engine/DBLK_GetType.cpp"

LAB_TEST(0x005BF8E0, 25, DBLK_GetType) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BF8E0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t data[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        uint8_t* const p = data + c.rng.below(0x30);
        lab::putp(self, 8, p);
        const uint32_t k = c.rng.below(6);
        if (k == 0) lab::put32(self, 4, 0);                       // empty
        else if (k == 1) { lab::put32(self, 4, c.rng.u32() | 1u); *p = 0xFF; }
        else if (k == 2) { lab::put32(self, 4, 1); *p = (uint8_t)(c.rng.u32() | 0xC0); }   // both high bits set, low bits random
        else if (k == 3) { lab::put32(self, 4, 0x80000000u); *p = (uint8_t)(c.rng.u32() & 0x3F); }
        else lab::put32(self, 4, c.rng.u32() | 1u);               // type byte is random (0xFF now and then by chance)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::DBLK_GetType(self, nullptr); });
    }
}
