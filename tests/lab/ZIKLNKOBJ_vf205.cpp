// Differential test: ZIKLNKOBJ_vf205 (0x00471690) against the original code, with a mock vtable for slot 206 (the five string addresses are logged).
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf205.cpp"

LAB_TEST(0x00471690, 108, ZIKLNKOBJ_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the result of the last vf206 call
    const Fn original = (Fn)0x00471690;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockU32<206, const void*>::fn);
    alignas(16) uint8_t self[0x130];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf205(self, nullptr); });
    }
}
