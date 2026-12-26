// Differential test: ZIKLNKOBJ_vf227 (0x004704D0) against the original code, with a mock vtable for slot 164.
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf227.cpp"

LAB_TEST(0x004704D0, 11, ZIKLNKOBJ_vf227) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004704D0;
    lab::MockVT vt;
    vt.set(164, (void*)&lab::MockU32<164, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf227(self, nullptr); });
    }
}
