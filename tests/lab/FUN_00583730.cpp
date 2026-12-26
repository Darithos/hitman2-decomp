// Differential test: FUN_00583730 (0x00583730, `mov [0x006B5F34],0 ; ret`) against the original code. The function never writes EAX: the original is called through lab::EaxThunk with a random
// entry EAX, passed as `entryEax` to the reimplementation, and the full EAX is compared. The global (declared, random before each run) must be 0 afterwards.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00583730.cpp"

LAB_TEST(0x00583730, 11, FUN_00583730) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00583730);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006B5F34, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return h2::impl::FUN_00583730(ecxv, k); });
    }
}
