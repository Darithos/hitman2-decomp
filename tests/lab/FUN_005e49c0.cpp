// Differential test: FUN_005e49c0 (0x005E49C0, __thiscall (this, v), RET 4): [this+0x18] = (uint8_t)v; only AL is written (`mov al,[esp+4]`), so EAX = (entry EAX & 0xFFFFFF00) | (v & 0xFF): the original is
// called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte at +0x18 is checked through the Scene.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e49c0.cpp"

LAB_TEST(0x005E49C0, 10, FUN_005e49c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005E49C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();                 // the high bytes of the argument must not reach the store or EAX
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005e49c0(self, k, v); });
    }
}
