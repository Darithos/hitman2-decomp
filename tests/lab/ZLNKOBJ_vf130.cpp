// Differential test: ZLNKOBJ_vf130 (0x0047C630) against the original code, with mock vtables for the two objects at this+0x5C / +0x60.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf130.cpp"

LAB_TEST(0x0047C630, 53, ZLNKOBJ_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047C630;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockZ<6, uint32_t>::fn);
    alignas(16) uint8_t self[0x80], first[0x40], second[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(first, sizeof first);
    sc.add(second, sizeof second);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, first, sizeof first);
        lab::fill(c.rng, second, sizeof second);
        lab::putp(first, 0, vt.slot);
        lab::putp(second, 0, vt.slot);
        lab::putp(self, 0x5C, (c.rng.below(4) == 0) ? nullptr : first);
        lab::putp(self, 0x60, (c.rng.below(3) == 0) ? nullptr : second);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKOBJ_vf130(self, nullptr, a); });
    }
}
