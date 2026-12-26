// Differential test: FUN_005b8260 (0x005B8260, __thiscall, two arguments, RET 8) against the original code. EAX is never written, so the original is called through lab::EaxThunk with a random
// entry EAX (also passed as `entryEax`) and all 32 bits are compared. The first argument equals 0x10 about half of the time (the byte [this+5] is then cleared).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b8260.cpp"

LAB_TEST(0x005B8260, 14, FUN_005b8260) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x005B8260);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = (c.rng.below(2) == 0) ? 0x10u : (c.rng.below(3) == 0 ? 0x11u + c.rng.below(2) * 0xFFFFFFFEu : c.rng.u32());
        const uint32_t a2 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005b8260(self, k, a1, a2); });
    }
}
