// Differential test: FUN_00598b50 (0x00598B50, thiscall, RET 4): swap the byte at this+0x10 with the low byte of the argument; EAX = (entry EAX & 0xFFFFFF00) | old byte.
// The original runs through lab::EaxThunk with a random entry EAX, ours gets the same value as `entryEax`; the full EAX is compared. The argument's upper 24 bits are random:
// only its low byte may be used.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00598b50.cpp"

LAB_TEST(0x00598B50, 13, FUN_00598b50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00598B50);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        uint32_t v = c.rng.u32();
        if ((i & 7) == 0) v = 0;
        if ((i & 7) == 1) v = 0xFFFFFF00u;                 // low byte 0, upper bits set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_00598b50(self, k, v); });
    }
}
