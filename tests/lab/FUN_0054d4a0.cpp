// Differential test: FUN_0054d4a0 (0x0054D4A0) against the original code: `mov eax,[0x00692828] ; ret`. The global dword is declared (random per case, plus boundary patterns);
// the full EAX is compared; ECX is a random block (never read).
#include "lab.h"
#include "../../src/engine/FUN_0054d4a0.cpp"

LAB_TEST(0x0054D4A0, 6, FUN_0054d4a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054D4A0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x00692828, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x00692828, (i % 14 == 0) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054d4a0(self, nullptr); });
    }
}
