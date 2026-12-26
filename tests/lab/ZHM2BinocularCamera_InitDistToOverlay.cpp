// Differential test: ZHM2BinocularCamera_InitDistToOverlay (0x004EBB10): two constant stores, EAX = 0x43F00000 compared in full.
#include "lab.h"
#include "../../src/engine/ZHM2BinocularCamera_InitDistToOverlay.cpp"

LAB_TEST(0x004EBB10, 18, ZHM2BinocularCamera_InitDistToOverlay) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EBB10;
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2BinocularCamera_InitDistToOverlay(self, nullptr); });
    }
}
