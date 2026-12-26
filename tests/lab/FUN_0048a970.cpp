// Differential test: FUN_0048a970 (0x0048A970) against the original code. One read-modify-write (set bit 0 of [this+0x84]); EAX never written.
// The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`; the full EAX and the object memory are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0048a970.cpp"

LAB_TEST(0x0048A970, 8, FUN_0048a970) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0048A970);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2)) lab::put32(self, 0x84, c.rng.below(2) ? 0xFFFFFFFEu : 0u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048a970(self, k); });
    }
}
