// Differential test: FUN_00410d90 (0x00410D90) against the original code. Stores 0 at this+0x84; EAX is the caller's EAX on entry (lab::EaxThunk), full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00410d90.cpp"

LAB_TEST(0x00410D90, 13, FUN_00410d90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00410D90);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00410d90(self, k, a); });
    }
}
