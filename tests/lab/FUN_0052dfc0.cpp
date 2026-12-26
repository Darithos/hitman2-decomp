// Differential test: FUN_0052dfc0 (0x0052DFC0, `mov eax,[0x006908B4] ; ret`) against the original code. The global is declared and randomised per case; EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0052dfc0.cpp"

LAB_TEST(0x0052DFC0, 6, FUN_0052dfc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0052DFC0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006908B4, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if ((i & 7) == 0) sc.setG<uint32_t>(0x006908B4, 0u);
        if ((i & 7) == 1) sc.setG<uint32_t>(0x006908B4, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0052dfc0(self, nullptr); });
    }
}
