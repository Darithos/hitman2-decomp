// Differential test: FUN_00410200 (0x00410200) against the original code: `mov al,1 ; ret 8` (two ignored stack arguments). Only AL is written, so EAX = (entry EAX & 0xFFFFFF00) | 1: the original is called
// through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00410200.cpp"

LAB_TEST(0x00410200, 5, FUN_00410200) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00410200);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00410200(self, k, a1, a2); });
    }
}
