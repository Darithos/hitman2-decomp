// Differential test: ZLNKOBJ_vf166 (0x0047D110) against the original code, with a mock vtable for slot 170 (random base addresses, wrapping included).
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf166.cpp"

LAB_TEST(0x0047D110, 37, ZLNKOBJ_vf166) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0047D110;
    lab::MockVT vt;
    vt.set(170, (void*)&lab::MockU32<170>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(4);
        const int32_t index = (k == 0) ? (int32_t)c.rng.u32() : (k == 1) ? -(int32_t)c.rng.below(5) : (int32_t)c.rng.below(100);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::ZLNKOBJ_vf166(self, nullptr, index); });
    }
}
