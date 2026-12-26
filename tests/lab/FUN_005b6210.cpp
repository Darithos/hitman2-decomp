// Differential test: FUN_005b6210 (0x005B6210, `mov [ecx],0x65F480; ret`) against the original code. EAX is never written: the original is called through lab::EaxThunk with a random entry
// EAX (also passed as `entryEax`), all 32 bits are compared; the vtable store is checked through the post-state of the block.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b6210.cpp"

LAB_TEST(0x005B6210, 7, FUN_005b6210) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005B6210);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b6210(self, k); });
    }
}
