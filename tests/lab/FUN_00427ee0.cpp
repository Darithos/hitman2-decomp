// Differential test: FUN_00427ee0 (0x00427EE0) against the original code (__thiscall, no argument, plain RET): this->0x24 = 0 and EAX is never written, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00427ee0.cpp"

LAB_TEST(0x00427EE0, 8, FUN_00427ee0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00427EE0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00427ee0(self, k); });
    }
}
