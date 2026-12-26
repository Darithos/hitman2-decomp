// Differential test: FUN_00414020 (0x00414020) against the original code. `mov byte [ecx+0x7B4],0 ; ret`: EAX is never written (the CALLER's EAX comes back).
// The original is called through lab::EaxThunk with a random entry EAX K, ours gets the same K as entryEax; the full 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00414020.cpp"

LAB_TEST(0x00414020, 8, FUN_00414020) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00414020);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x7C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00414020(self, k); });
    }
}
