// Differential test: FUN_0054a880 (0x0054A880): `mov eax,[0x006924F0] ; ret`. Global fixture: 0x006924F0 (a dword, returned as is), randomised per case and set to 0 now and then.
#include "lab.h"
#include "../../src/engine/FUN_0054a880.cpp"

LAB_TEST(0x0054A880, 6, FUN_0054a880) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054A880;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006924F0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x006924F0, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054a880(self, nullptr); });
    }
}
