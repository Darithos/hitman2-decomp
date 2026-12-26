// Differential test: FUN_005ed6e0 (0x005ED6E0, `mov dword ptr [ecx],0x006616D0 ; ret`) against the original code. EAX is never written, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the vtable dword at +0 is written and compared in the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ed6e0.cpp"

LAB_TEST(0x005ED6E0, 7, FUN_005ed6e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005ED6E0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed6e0(self, k); });
    }
}
