// Differential test: FUN_005fad30 (0x005FAD30). Fields: dword [this+0x4B] (zero / non-zero), bytes [this+0x47] and [this+0x11] (zero / non-zero; +0x11 is cleared on success). EAX =
// ([this+0x4B] & 0xFFFFFF00) | b compared in full (upper bits come from the dword on every path); the post-state shows the clear of +0x11. All four field combinations are driven.
#include "lab.h"
#include "../../src/engine/FUN_005fad30.cpp"

LAB_TEST(0x005FAD30, 31, FUN_005fad30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAD30;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t m = c.rng.u32();
        if (m & 1) lab::put32(self, 0x4B, (m & 2) ? 0u : (c.rng.u32() | 1u));            // dword zero / non-zero (low byte zero too in some cases)
        else if (m & 2) lab::put32(self, 0x4B, c.rng.u32() & 0xFFFFFF00u);                  // non-zero upper bits, zero low byte
        if (m & 4) self[0x47] = 0;
        if (m & 8) self[0x11] = 0;
        const uint32_t lowOnly = c.rng.below(8);
        if (lowOnly == 0) lab::put32(self, 0x4B, c.rng.u32() & 0xFFu);                      // only the low byte set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fad30(self, nullptr); });
    }
}
