// Differential test: ZPATHGROUP_vf082 (0x004C3D90) against the original code, with a mock vtable for slot 48.
#include "lab.h"
#include "../../src/engine/ZPATHGROUP_vf082.cpp"

LAB_TEST(0x004C3D90, 11, ZPATHGROUP_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C3D90;
    lab::MockVT vt;
    vt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);            // its result is what the function returns in EAX
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPATHGROUP_vf082(self, nullptr); });
    }
}
