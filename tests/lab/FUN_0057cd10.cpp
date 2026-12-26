// Differential test: FUN_0057cd10 (0x0057CD10, 11 bytes, `mov [0x006B5C7C],0 ; ret`): the global (declared, random before each run) is zero afterwards and EAX is the ENTRY EAX unchanged
// (the original is entered through lab::EaxThunk with a random EAX, the reimplementation gets it as `entryEax`); the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0057cd10.cpp"

LAB_TEST(0x0057CD10, 11, FUN_0057cd10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0057CD10);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006B5C7C, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        void* const self = (void*)(uintptr_t)c.rng.u32();                  // ECX is never read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0057cd10(self, k); });
    }
}
