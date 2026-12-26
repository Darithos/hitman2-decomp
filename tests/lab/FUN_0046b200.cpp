// Differential test: FUN_0046b200 (0x0046B200, dynamic initialiser: [0x006AB808] = 0x00647E48; plain RET) against the original code. The original is entered with a
// chosen EAX (lab::EaxThunk, plain cdecl call, no argument); the same value is passed as `entryEax`, our version gets a random ECX (not an input). Full EAX compared.
// The global is declared with a dword on each side (0x006AB804..0x006AB80F), randomised per case (sometimes already holding the stored value), compared afterwards.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0046b200.cpp"

LAB_TEST(0x0046B200, 11, FUN_0046b200) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x0046B200);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006AB804, 12);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        if (i % 11 == 0) sc.setG<uint32_t>(0x006AB808, 0x00647E48u);
        const uint32_t k = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();   // the caller's EAX on entry
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0046b200(junkEcx, k); });
    }
}
