// Differential test: FUN_0040af30 (0x0040AF30) against the original code (__thiscall, one argument, RET 4). Only AL is written: EAX = (entry EAX & 0xFFFFFF00) | (arg & 0xFF), so the original is called
// through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte this+0x14 receives the low byte of the argument.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040af30.cpp"

LAB_TEST(0x0040AF30, 10, FUN_0040af30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0040AF30);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_0040af30(self, k, arg); });
    }
}
