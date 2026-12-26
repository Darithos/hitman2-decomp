// Differential test: FUN_00505040 (0x00505040, `mov byte ptr [ecx+0x18],1 ; ret`) against the original code. The original never writes EAX: it is entered through lab::EaxThunk with a
// random EAX and must hand it back; the reimplementation takes the same value as `entryEax`. The byte store is compared through the Scene.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00505040.cpp"

LAB_TEST(0x00505040, 5, FUN_00505040) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00505040);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00505040(self, k); });
    }
}
