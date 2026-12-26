// Differential test: FUN_0050aa70 (0x0050AA70) against the original code. __thiscall, no stack argument; reads the byte at this+0x7A4, clears bit 4, zeroes the dword at this+0x75A and
// writes the byte back; EAX = (callerEAX & 0xFFFFFF00) | the masked byte (only AL is written). The original is entered through lab::EaxThunk with a random EAX; the same value is the
// reimplementation's `entryEax`; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0050aa70.cpp"

LAB_TEST(0x0050AA70, 25, FUN_0050aa70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0050AA70);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i & 1) self[0x7A4] = (i & 2) ? 0xFFu : 0x10u;                  // boundary: bit 4 set, all ones
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0050aa70(self, k); });
    }
}
