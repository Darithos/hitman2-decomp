// Differential test: ZHM2MovementGuide_DisableUpperBody (0x0052C6B0, plain RET) against the original code. Only AL is written (`mov al,[ecx+0x48F] ; test al,al ; setz al`), so the original
// is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte at +0x48F is driven zero / non-zero.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHM2MovementGuide_DisableUpperBody.cpp"

LAB_TEST(0x0052C6B0, 12, ZHM2MovementGuide_DisableUpperBody) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0052C6B0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x4A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2) == 0) self[0x48F] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementGuide_DisableUpperBody(self, k); });
    }
}
