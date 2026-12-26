// Differential test: FUN_0040ea80 (0x0040EA80) against the original code. `xor al,al` only: EAX bits 8..31 are the caller's EAX (lab::EaxThunk), full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040ea80.cpp"

LAB_TEST(0x0040EA80, 5, FUN_0040ea80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x0040EA80);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        const uint32_t k = c.rng.u32();                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d, e); }, [&] { return h2::impl::FUN_0040ea80(self, k, a, b, d, e); });
    }
}
