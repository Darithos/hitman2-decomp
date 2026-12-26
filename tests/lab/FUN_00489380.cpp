// Differential test: FUN_00489380 (0x00489380) against the original code. No callee, no argument: four stores; EAX = entry EAX with bits 0..7 cleared.
// The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`; the full EAX and the object memory are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00489380.cpp"

LAB_TEST(0x00489380, 35, FUN_00489380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00489380);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00489380(self, k); });
    }
}
