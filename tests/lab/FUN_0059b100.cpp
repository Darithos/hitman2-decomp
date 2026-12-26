// Differential test: FUN_0059b100 (0x0059B100, __thiscall, one stack argument, RET 4) against the original code. Only AL is written (`mov al,[esp+4]`): EAX = (entry EAX & 0xFFFFFF00) | low byte
// of the argument, so the original is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`) and all 32 bits are compared; the byte at +4 is the stored output.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0059b100.cpp"

LAB_TEST(0x0059B100, 10, FUN_0059b100) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0059B100);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32(), v = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_0059b100(self, k, v); });
    }
}
