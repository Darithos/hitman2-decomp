// Differential test: ZTRACKLNKHM2_vf423 (0x0050B9A0) against the original code.
// EAX at the RET: `value` (the full dword) when the new bit 0 is set, else (entry EAX & 0xFFFFFF00) | new byte: the original is called through lab::EaxThunk with a random K,
// the reimplementation gets the same K as entryEax, and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZTRACKLNKHM2_vf423.cpp"

LAB_TEST(0x0050B9A0, 43, ZTRACKLNKHM2_vf423) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x0050B9A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x7B0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t value = c.rng.u32(), flag = c.rng.u32();    // only bit 0 of the low byte of `flag` counts
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value, flag); }, [&] { return h2::impl::ZTRACKLNKHM2_vf423(self, k, value, flag); });
    }
}
