// Differential test: FUN_00428ea0 (0x00428EA0, `mov eax,[esp+4] ; mov [0x006A844C],eax ; ret 4`) against the original code: the global dword 0x006A844C is declared,
// randomised and compared; the argument takes random and boundary values; the full EAX (= the argument) is compared. ECX is junk on both sides (not an input).
#include "lab.h"
#include "../../src/engine/FUN_00428ea0.cpp"

LAB_TEST(0x00428EA0, 12, FUN_00428ea0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x00428EA0;
    lab::Scene sc;
    sc.global(0x006A844C, 4);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t a = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::FUN_00428ea0(junkEcx, nullptr, a); });
    }
}
