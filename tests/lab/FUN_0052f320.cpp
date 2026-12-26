// Differential test: FUN_0052f320 (0x0052F320, `mov byte ptr [ecx+0x67c],1 ; ret`) against the original code. The original is entered with a chosen EAX (lab::EaxThunk) and the same value
// is passed as `entryEax`; the full EAX is compared (the function never writes EAX), and the post-state of the object (the flag byte).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0052f320.cpp"

LAB_TEST(0x0052F320, 8, FUN_0052f320) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0052F320);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x700];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0052f320(self, k); });
    }
}
