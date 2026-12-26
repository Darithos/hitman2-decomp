// Differential test: FUN_005c1f10 (0x005C1F10, vec3 negate in place with FLD / FCHS / FSTP) against the original code. __thiscall, no argument, plain RET; EAX is never written, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits of EAX are compared. The three floats are driven through special patterns (zeros, +-1, denormal, NaNs incl. signalling, infinities)
// and random bits; the stored bits are compared through the post-state. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005c1f10.cpp"

LAB_TEST(0x005C1F10, 23, FUN_005c1f10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005C1F10);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 3; ++k) lab::put32(self, k * 4, lab::specialF32(c.rng));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c1f10(self, k); });
    }
}
