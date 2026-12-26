// Differential test: FUN_00526b80 (0x00526B80, `mov dword ptr [ecx],0x64B380 ; ret`) against the original code. The original never writes EAX, so it is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; dword 0 of the object must be the base vtable.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00526b80.cpp"

LAB_TEST(0x00526B80, 7, FUN_00526b80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00526B80);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00526b80(self, k); });
    }
}
