// Differential test: FUN_00416510 (0x00416510) against the original code: `mov eax,0xF4240 ; ret`. The original is entered with a random EAX (lab::EaxThunk) so a version that
// left the caller's EAX would differ; ECX is a random block (never read); the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00416510.cpp"

LAB_TEST(0x00416510, 6, FUN_00416510) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00416510);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00416510(self, nullptr); });
    }
}
