// Differential test: FUN_005b7900 (0x005B7900) against the original code (__thiscall, no argument, plain RET). The byte [this+4] is toggled (0 -> 1, non-zero -> 0); only AL of EAX is written,
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared, together with the memory.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b7900.cpp"

LAB_TEST(0x005B7900, 12, FUN_005b7900) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005B7900);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) self[4] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b7900(self, k); });
    }
}
