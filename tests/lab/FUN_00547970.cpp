// Differential test: FUN_00547970 (0x00547970) against the original code: `mov eax,[0x006921B0] ; ret`. The global dword is declared (random per case, plus boundary patterns);
// the full EAX is compared; ECX is a random block (never read).
#include "lab.h"
#include "../../src/engine/FUN_00547970.cpp"

LAB_TEST(0x00547970, 6, FUN_00547970) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00547970;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006921B0, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x006921B0, (i % 14 == 0) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00547970(self, nullptr); });
    }
}
