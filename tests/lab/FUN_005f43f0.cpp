// Differential test: FUN_005f43f0 (0x005F43F0) against the original code (__thiscall, no argument, plain RET): `mov al,[ecx+0xa273] ; ret`. Only AL is written, so EAX = (entry EAX & 0xFFFFFF00) | byte;
// the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. Nothing may be written.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f43f0.cpp"

LAB_TEST(0x005F43F0, 7, FUN_005f43f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005F43F0);
    const Fn original = th.as<Fn>();
    static uint8_t self[0xA290];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f43f0(self, k); });
    }
}
