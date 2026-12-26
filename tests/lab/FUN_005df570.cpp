// Differential test: FUN_005df570 (0x005DF570, no argument, plain RET) against the original code: `mov eax,[0x006C6EA4] ; ret`. The global is a scene global (random before each run,
// boundary values 0 and 0xFFFFFFFF); EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005df570.cpp"

LAB_TEST(0x005DF570, 6, FUN_005df570) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x005DF570;
    lab::Scene sc;
    sc.global(0x006C6EA4, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        if ((i & 7) == 0) sc.setG<uint32_t>(0x006C6EA4, 0u);
        if ((i & 7) == 1) sc.setG<uint32_t>(0x006C6EA4, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005df570(); });
    }
}
