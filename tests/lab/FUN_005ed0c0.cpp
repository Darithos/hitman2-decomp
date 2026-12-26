// Differential test: FUN_005ed0c0 (0x005ED0C0, `mov [ecx],0x6617F8 ; ret`) against the original code. EAX is never written, so the original is entered through lab::EaxThunk with a random
// EAX (also passed as `entryEax`) and all 32 bits of the result are compared; the vtable dword must be stored and nothing else may change.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ed0c0.cpp"

LAB_TEST(0x005ED0C0, 7, FUN_005ed0c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005ED0C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed0c0(self, k); });
    }
}
