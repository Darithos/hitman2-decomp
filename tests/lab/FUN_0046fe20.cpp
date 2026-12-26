// Differential test: FUN_0046fe20 (0x0046FE20, __thiscall, one stack argument, RET 4) against the original code. Only AL is written (the old flag byte), so EAX = (entry EAX & 0xFFFFFF00) | old:
// the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. Only the low byte of the argument is stored: the argument has
// random high bytes. The byte at this+0 must be replaced, its neighbours untouched.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0046fe20.cpp"

LAB_TEST(0x0046FE20, 11, FUN_0046fe20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0046FE20);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_0046fe20(self, k, v); });
    }
}
