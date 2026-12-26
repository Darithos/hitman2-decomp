// Differential test: ZPlayer_vf359 (0x0045D500) against the original code: a jump-table switch (`jmp [edx*4+0x45D568]`) on the kind byte of a descriptor, returning addresses of .data
// records. Every kind 0..9 is driven (so every table target executes: indices 0/5, 1/2, 3/4/7, 6, 8, 9), kinds 10..255 take the `ja` default, and the flag byte desc[1] is zero / non-zero
// (also with only the high bits set: `test al,al` tests the whole byte). The full EAX is compared; the descriptor block is a Scene region (nothing may be written). The original is called
// with a random entry EAX through lab::EaxThunk: every exit overwrites EAX completely.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZPlayer_vf359.cpp"

LAB_TEST(0x0045D500, 103, ZPlayer_vf359) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x0045D500);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t desc[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(desc, sizeof desc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, desc, sizeof desc);
        const unsigned kind = (i % 3 == 0) ? c.rng.below(256) : (unsigned)(i % 10);
        desc[0] = (uint8_t)kind;
        switch (c.rng.below(4)) { case 0: desc[1] = 0; break; case 1: desc[1] = 1; break; case 2: desc[1] = 0x80; break; default: break; }
        th.set(c.rng.u32());
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, desc, a2, a3); }, [&] { return h2::impl::ZPlayer_vf359(self, nullptr, desc, a2, a3); });
    }
}
