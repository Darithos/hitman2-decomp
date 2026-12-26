// Differential test: FUN_005216d0 (0x005216D0, plain RET) against the original code. The flag byte at +0x10 is 0 for part of the cases (then EAX = [this+4], full), else 1 / 0x80 / random
// (then only AL is written: EAX = (caller's EAX & 0xFFFFFF00) | flag), so the original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005216d0.cpp"

LAB_TEST(0x005216D0, 20, FUN_005216d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005216D0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(5)) { case 0: case 1: self[0x10] = 0; break; case 2: self[0x10] = 1; break; case 3: self[0x10] = 0x80; break; default: break; }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005216d0(self, k); });
    }
}
