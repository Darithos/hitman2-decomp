// Differential test: FUN_005f8320 (0x005F8320) against the original code: `mov al,1 ; ret 0x18` (six stack arguments popped, none read). Only AL is written, so EAX = (entry EAX & 0xFFFFFF00) | 1:
// the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. A wrong RET n would unbalance the stack of the harness; nothing
// may be written.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f8320.cpp"

LAB_TEST(0x005F8320, 5, FUN_005f8320) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005F8320);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6); }, [&] { return h2::impl::FUN_005f8320(self, k, a1, a2, a3, a4, a5, a6); });
    }
}
