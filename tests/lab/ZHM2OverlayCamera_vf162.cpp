// Differential test: ZHM2OverlayCamera_vf162 (0x004EF760) against the original code. Global fixture: 0x0068C2D4 (4 bytes, read only), randomised per case.
// The return value is the full EAX (the dword of the global).
#include "lab.h"
#include "../../src/engine/ZHM2OverlayCamera_vf162.cpp"

LAB_TEST(0x004EF760, 6, ZHM2OverlayCamera_vf162) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EF760;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068C2D4, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2OverlayCamera_vf162(self, nullptr); });
    }
}
