// Differential test: FUN_0046fe10 (0x0046FE10, __thiscall, no argument, plain RET) against the original code. Only AL is written (`mov al,[ecx]`): EAX = (entry EAX & 0xFFFFFF00) | [this+0],
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0046fe10.cpp"

LAB_TEST(0x0046FE10, 3, FUN_0046fe10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0046FE10);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) self[0] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0046fe10(self, k); });
    }
}
