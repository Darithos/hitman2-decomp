// Differential test: ZTRACKLNKHM2_vf265 (0x005096B0) against the original code (the whole EAX is compared: exactly 0 or 1).
#include "lab.h"
#include "../../src/engine/ZTRACKLNKHM2_vf265.cpp"

LAB_TEST(0x005096B0, 14, ZTRACKLNKHM2_vf265) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005096B0;
    lab::MockVT vt;
    vt.set(337, (void*)&lab::MockZ<337>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZTRACKLNKHM2_vf265(self, nullptr); });
    }
}
