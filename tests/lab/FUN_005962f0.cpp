// Differential test: FUN_005962f0 (0x005962F0, thiscall, RET 4): byte [this+0x1A7] = low byte of the argument; EAX = (entry EAX & 0xFFFFFF00) | that byte (`mov al,[esp+4]` writes only AL).
// The original runs through lab::EaxThunk with a random entry EAX, ours gets the same value as `entryEax`; the full EAX is compared; the argument's upper bits are random.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005962f0.cpp"

LAB_TEST(0x005962F0, 13, FUN_005962f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005962F0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        uint32_t v = c.rng.u32();
        if ((i & 7) == 0) v = 0;
        if ((i & 7) == 1) v = 0xFFFFFF00u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005962f0(self, k, v); });
    }
}
