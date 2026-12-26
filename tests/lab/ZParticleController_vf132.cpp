// Differential test: ZParticleController_vf132 (0x00422480) against the original code: `and dword ptr [ecx+8],0xFFFFFFBF; mov al,1; ret 4`. Only AL is written by the original, so
// EAX bits 8..31 are the caller's: the original is called through lab::EaxThunk with a random entry EAX and the same value is passed as entryEax. The flag dword at +8 is
// randomised (every bit pattern incl. bit 6 set and clear); the post-state of the object is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZParticleController_vf132.cpp"

LAB_TEST(0x00422480, 9, ZParticleController_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00422480);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i & 1) lab::put32(self, 8, lab::get32(self, 8) | 0x40u); else lab::put32(self, 8, lab::get32(self, 8) & ~0x40u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZParticleController_vf132(self, k, a1); });
    }
}
