// Differential test: FUN_0040ad70 (0x0040AD70) against the original code (__thiscall, no argument, plain RET). Only AL is written: EAX = (entry EAX & 0xFFFFFF00) | [this+0x19], so the original is
// called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte +0x19 must be cleared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040ad70.cpp"

LAB_TEST(0x0040AD70, 8, FUN_0040ad70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040AD70);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) self[0x19] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040ad70(self, k); });
    }
}
