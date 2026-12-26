// Differential test: FUN_005fabc0 (0x005FABC0): `mov al,[ecx+0x49] ; ret`. Only AL is written: EAX = (entry EAX & 0xFFFFFF00) | [this+0x49], so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fabc0.cpp"

LAB_TEST(0x005FABC0, 4, FUN_005fabc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005FABC0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fabc0(self, k); });
    }
}
