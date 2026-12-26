// Differential test: FUN_00534c90 (0x00534C90, `mov dword ptr [0x006B001C],0x0065AAF4 ; ret`) against the original code. The original is entered with a chosen EAX
// (lab::EaxThunk, plain cdecl call, no argument); the same value is passed as `entryEax`, our version gets a random ECX (not an input). The global dword 0x006B001C is
// declared, randomised before every case and compared afterwards; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00534c90.cpp"

LAB_TEST(0x00534C90, 11, FUN_00534c90) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x00534C90);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006B001C, 4);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t k = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();   // the caller's EAX on entry
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00534c90(junkEcx, k); });
    }
}
