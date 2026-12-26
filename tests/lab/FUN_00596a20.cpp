// Differential test: FUN_00596a20 (0x00596A20, thiscall, no stack argument, plain RET): stores 300.0f, -500.0f, -4.0f at this+0x29, +0x2D, +0x31 (unaligned); never writes EAX, so the
// CALLER's EAX comes back: the original runs through lab::EaxThunk with a random entry EAX, ours gets the same value as `entryEax`; the full EAX and the block are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00596a20.cpp"

LAB_TEST(0x00596A20, 22, FUN_00596a20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00596A20);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00596a20(self, k); });
    }
}
