// Differential test: FUN_005dd410 (0x005DD410, __thiscall, no stack argument, plain RET): [this+7] |= 0x40. EAX is never written: the caller's EAX comes back unchanged, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005dd410.cpp"

LAB_TEST(0x005DD410, 5, FUN_005dd410) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005DD410);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd410(self, k); });
    }
}
