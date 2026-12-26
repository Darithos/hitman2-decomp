// Differential test: ZLNKOBJ_vf135 (0x0047F050) against the original code, with a mock vtable for slot 133 (the float constants are logged as raw bits).
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf135.cpp"

LAB_TEST(0x0047F050, 33, ZLNKOBJ_vf135) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = the result of the vf133 call
    const Fn original = (Fn)0x0047F050;
    lab::MockVT vt;
    vt.set(133, (void*)&lab::MockU32<133, uint32_t, uint32_t, uint32_t, float, float>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZLNKOBJ_vf135(self, nullptr, a, b); });
    }
}
