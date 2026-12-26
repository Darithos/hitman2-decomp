// Differential test: FUN_00425c10 (0x00425C10, vtable 0x0063F598 slot 10) against the original `mov byte [ecx+0x50],1 ; ret` (5 bytes; NOP filler follows, not part of it).
// The original is entered with a random EAX K (lab::EaxThunk), ours gets K as entryEax: the full EAX is compared, plus the whole object (post-state), with the flag
// byte at +0x50 forced to 0 / 1 / random before the call.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00425c10.cpp"

LAB_TEST(0x00425C10, 5, FUN_00425c10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00425C10);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t m = c.rng.u32() % 3;
        if (m < 2) self[0x50] = static_cast<uint8_t>(m);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00425c10(self, k); });
    }
}
