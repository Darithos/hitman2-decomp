// Differential test: FUN_004566c0 (0x004566C0) against the original code: `mov dword ptr [ecx],0x6465A4 ; ret` (__thiscall, no argument). EAX is never written, so the original
// is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the vtable dword must be written and nothing else.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004566c0.cpp"

LAB_TEST(0x004566C0, 7, FUN_004566c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004566C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004566c0(self, k); });
    }
}
