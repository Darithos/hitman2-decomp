// Differential test: FUN_005dd420 (0x005DD420, __thiscall, one stack argument, RET 4): [this+7] |= 0x90 when the LOW BYTE of the argument is non-zero, else [this+7] &= 0x6F. Only AL is written (`mov al,[esp+4]`):
// EAX = (entry EAX & 0xFFFFFF00) | (arg & 0xFF) on both paths, so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
// The argument's upper bits are random while the low byte is 0 (they must not count as "non-zero").
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005dd420.cpp"

LAB_TEST(0x005DD420, 22, FUN_005dd420) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005DD420);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a;
        switch (c.rng.below(4)) {
            case 0: a = c.rng.u32() & 0xFFFFFF00u; break;               // low byte 0, upper bits set
            case 1: a = 1; break;
            case 2: a = 0; break;
            default: a = c.rng.u32(); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005dd420(self, k, a); });
    }
}
