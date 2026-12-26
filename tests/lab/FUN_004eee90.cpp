// Differential test: FUN_004eee90 (0x004EEE90): one constant store at this+0x193, EAX untouched: the original runs through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and
// the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004eee90.cpp"

LAB_TEST(0x004EEE90, 11, FUN_004eee90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004EEE90);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004eee90(self, k); });
    }
}
