// Differential test: FUN_005d5780 (0x005D5780) against the original code: `mov [ecx],0x6610E0 ; ret` -- EAX is never written, so the CALLER's EAX comes back. The original is entered with a
// chosen EAX (lab::EaxThunk); the same value is passed as `entryEax`; the full 32 bits and the stored vtable pointer (post-state of `self`) are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005d5780.cpp"

LAB_TEST(0x005D5780, 7, FUN_005d5780) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005D5780);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d5780(self, k); });
    }
}
