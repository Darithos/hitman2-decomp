// Differential test: ZLNKOBJ_vf192 (0x0047D190) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf192.cpp"

LAB_TEST(0x0047D190, 48, ZLNKOBJ_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047D190;
    lab::MockVT vt;
    vt.set(191, (void*)&lab::MockBool<191, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x20, c.rng.below(7));                    // 0..6 elements
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZLNKOBJ_vf192(self, nullptr); }, 0xFFu);
    }
}
