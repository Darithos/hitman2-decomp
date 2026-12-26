// Differential test: ZLNKWHANDS_vf292 (0x004845C0) against the original code. No mocks: the only callee, 0x0046FE10 (`mov al,[ecx] ; ret`: writes ONLY AL), runs for real on both sides.
// The original returns the CALLER's EAX with AL replaced by the flag byte at +0x293, so it is called through lab::EaxThunk with a random entry EAX, the same value is passed to the
// reimplementation as `entryEax`, and all 32 bits are compared. The flag byte is zero about a third of the time (the `or [esi+0x105],0x400000` is skipped then).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKWHANDS_vf292.cpp"

LAB_TEST(0x004845C0, 30, ZLNKWHANDS_vf292) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004845C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) self[0x293] = 0;
        if (c.rng.below(5) == 0) lab::put32(self, 0x105, 0x400000u);                  // bit already set
        const uint32_t k = c.rng.u32();                                               // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf292(self, k); });
    }
}
