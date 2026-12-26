// Differential test: ZCONTROL_vf177 (0x004BEEB0) against the original code. `mov al,[ecx+0x88] ; ret`: EAX = (caller's EAX & 0xFFFFFF00) | byte, compared in all 32 bits
// with a random entry EAX (lab::EaxThunk).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf177.cpp"

LAB_TEST(0x004BEEB0, 7, ZCONTROL_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BEEB0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) self[0x88] = 0;
        if (c.rng.below(4) == 0) self[0x88] = 0xFF;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf177(self, k); });
    }
}
