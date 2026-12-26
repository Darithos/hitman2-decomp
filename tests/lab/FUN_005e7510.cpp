// Differential test: FUN_005e7510 (0x005E7510) against the original code: thiscall getter of the dword at this+0x70; the object is random (plus boundary values at +0x70)
// and must be untouched; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005e7510.cpp"

LAB_TEST(0x005E7510, 4, FUN_005e7510) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E7510;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) lab::put32(self, 0x70, (i % 14 == 0) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e7510(self, nullptr); });
    }
}
