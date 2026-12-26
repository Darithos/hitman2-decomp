// Differential test: ZHM2MovementGuideToMatPos_WantControl (0x0052B960, RET 0xC) against the original code. Only AL is written (`mov al,[ecx+0x20] ; test al,al ; setnz al`), so the original is
// called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. The byte at +0x20 is driven zero / non-zero; the three stack arguments
// are random and ignored (the pop count is checked by the call itself returning to the harness).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHM2MovementGuideToMatPos_WantControl.cpp"

LAB_TEST(0x0052B960, 11, ZHM2MovementGuideToMatPos_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x0052B960);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) self[0x20] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZHM2MovementGuideToMatPos_WantControl(self, k, a1, a2, a3); });
    }
}
