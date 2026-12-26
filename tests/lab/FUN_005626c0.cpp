// Differential test: FUN_005626c0 (0x005626C0) against the original code: AL = the byte: `mov al,[ecx+0x602] ; ret`. The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`;
// the full EAX is compared. The byte at this+0x602 is driven over 0, 1 and random values.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005626c0.cpp"

LAB_TEST(0x005626C0, 7, FUN_005626c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005626C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x620];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t pick = c.rng.below(4);
        if (pick == 0) self[0x602] = 0;
        else if (pick == 1) self[0x602] = 1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005626c0(self, k); });
    }
}
