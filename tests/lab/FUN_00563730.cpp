// Differential test: FUN_00563730 (0x00563730) against the original code. this+0x5A1 holds a pointer to a dword (a separate block) that the function sets to 1 (low byte of the argument
// non-zero: EAX = that pointer) or 0 (low byte zero: EAX = the caller's EAX with AL = 0). The original is entered with a chosen EAX (lab::EaxThunk), the same value is passed as `entryEax`;
// the full EAX and the written dword are compared. The argument's upper bytes are random, so `argument != 0 but low byte == 0` is driven too.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00563730.cpp"

LAB_TEST(0x00563730, 38, FUN_00563730) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00563730);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x5C0];
    alignas(16) uint8_t target[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(self, 0x5A1, target + 4 * c.rng.below(4));
        uint32_t v = c.rng.u32();
        const uint32_t pick = c.rng.below(4);
        if (pick == 0) v &= 0xFFFFFF00u;                    // low byte zero (upper bytes random)
        else if (pick == 1) v = 0;
        else if (pick == 2) v = (v & 0xFFFFFF00u) | 1u;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_00563730(self, k, v); });
    }
}
