// Differential test: ZActor_vf354 (0x00465680) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZActor_vf354.cpp"

LAB_TEST(0x00465680, 13, ZActor_vf354) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00465680);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x5E0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();                           // only the low byte is used; the upper bytes must not leak
        const uint32_t k = c.rng.u32();                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf354(self, k, arg); });
    }
}
