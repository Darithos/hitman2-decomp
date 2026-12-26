// Differential test: FUN_00598560 (0x00598560, no stack argument, plain RET) against the original code: five float stores (+0x24..+0x34), EAX never written (the caller's EAX comes back).
// The original is entered through lab::EaxThunk with a random EAX K and the same K is passed as `entryEax`; the full EAX and the object post-state are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00598560.cpp"

LAB_TEST(0x00598560, 36, FUN_00598560) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00598560);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00598560(self, k); });
    }
}
