// Differential test: FUN_0056c9f0 (0x0056C9F0): `mov [0x006B595C],0 ; ret`. The global is declared (random input, compared output); the original never writes EAX, so it runs through
// lab::EaxThunk with a random entry EAX that is passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0056c9f0.cpp"

LAB_TEST(0x0056C9F0, 11, FUN_0056c9f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0056C9F0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006B595C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0056c9f0(self, k); });
    }
}
