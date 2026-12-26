// Differential test: ZLNKOBJ_vf136 (0x0047F080) against the original code, with a mock vtable for slots 138 and 134.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf136.cpp"

LAB_TEST(0x0047F080, 51, ZLNKOBJ_vf136) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047F080;
    lab::MockVT vt;
    vt.set(138, (void*)&lab::MockBool<138, uint32_t, uint32_t>::fn);
    vt.set(134, (void*)&lab::MockU32<134, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZLNKOBJ_vf136(self, nullptr, a, b); });
    }
}
