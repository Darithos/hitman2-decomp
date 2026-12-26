// Differential test: FUN_00425c30 (0x00425C30, vtable 0x0063F598 slot 12) against the original `mov al,[ecx+0x50] ; ret` (4 bytes; NOP filler follows, not part of it).
// The original is entered with a random EAX K (lab::EaxThunk), ours gets K as entryEax: the FULL 32-bit EAX is compared (bits 8..31 must be K's), plus the object
// post-state, with the flag byte at +0x50 forced to 0 / 1 / 0xFF / random before the call.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00425c30.cpp"

LAB_TEST(0x00425C30, 4, FUN_00425c30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00425C30);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint8_t kFlag[3] = {0, 1, 0xFF};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t m = c.rng.u32() % 4;
        if (m < 3) self[0x50] = kFlag[m];
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00425c30(self, k); });
    }
}
