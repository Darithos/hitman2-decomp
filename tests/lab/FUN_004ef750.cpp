// Differential test: FUN_004ef750 (0x004EF750, dynamic initialiser: [0x006AEF28] = 0x00654800; plain RET) against the original code. The original is entered with a
// chosen EAX (lab::EaxThunk, plain cdecl call, no argument); the same value is passed as `entryEax`, our version gets a random ECX (not an input). Full EAX compared.
// The global is declared with a dword on each side (0x006AEF24..0x006AEF2F), randomised per case (sometimes already holding the stored value), compared afterwards.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004ef750.cpp"

LAB_TEST(0x004EF750, 11, FUN_004ef750) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x004EF750);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006AEF24, 12);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        if (i % 11 == 0) sc.setG<uint32_t>(0x006AEF28, 0x00654800u);
        const uint32_t k = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();   // the caller's EAX on entry
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_004ef750(junkEcx, k); });
    }
}
