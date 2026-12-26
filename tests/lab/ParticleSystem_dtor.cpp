// Differential test: ParticleSystem_dtor (0x004D8E20) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ParticleSystem_dtor.cpp"

LAB_TEST(0x004D8E20, 7, ParticleSystem_dtor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004D8E20);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ParticleSystem_dtor(self, k); });
    }
}
