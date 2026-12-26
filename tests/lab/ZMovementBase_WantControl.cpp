// Differential test: ZMovementBase_WantControl (0x00457C30, `mov al,1 ; ret 0xC`) against the original code. Only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | 1: the original
// is entered through lab::EaxThunk with a random EAX and the same value is passed as `entryEax`; the full EAX is compared. `this` and the three stack arguments are random (not read).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZMovementBase_WantControl.cpp"

LAB_TEST(0x00457C30, 5, ZMovementBase_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00457C30);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZMovementBase_WantControl(self, k, a1, a2, a3); });
    }
}
