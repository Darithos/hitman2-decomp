// Differential test: FUN_00539190 (0x00539190, `mov dword ptr [ecx+0x16c],0 ; ret`) against the original code. The original is entered with a chosen EAX (lab::EaxThunk) and the same value
// is passed as `entryEax`; the full EAX is compared (the function never writes EAX), and the post-state of the object (the cleared dword).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00539190.cpp"

LAB_TEST(0x00539190, 11, FUN_00539190) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00539190);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00539190(self, k); });
    }
}
