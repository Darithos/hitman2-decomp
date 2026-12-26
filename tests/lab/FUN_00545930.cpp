// Differential test: FUN_00545930 (0x00545930, `mov [ecx],0x0065B7B8 ; ret`) against the original code. The original never writes EAX, so the caller's EAX comes back: it is entered through
// lab::EaxThunk with a random K and the reimplementation gets the same K as `entryEax`; the full EAX and the stored dword (post-state) are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00545930.cpp"

LAB_TEST(0x00545930, 7, FUN_00545930) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00545930);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00545930(self, k); });
    }
}
