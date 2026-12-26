// Differential test: LINKSORTREFTAB_ClearThis (0x005AF8F0): `mov dword ptr [ecx+0x28],0 ; ret` (__thiscall, no argument, plain RET). EAX is never written, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the dword at +0x28 must be cleared and nothing else may change.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/LINKSORTREFTAB_ClearThis.cpp"

LAB_TEST(0x005AF8F0, 8, LINKSORTREFTAB_ClearThis) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AF8F0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::LINKSORTREFTAB_ClearThis(self, k); });
    }
}
