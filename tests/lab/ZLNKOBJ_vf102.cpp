// Differential test: ZLNKOBJ_vf102 (0x0047C560) against the original code, comparing the whole object afterwards and the FULL EAX (the original ends in XOR EAX,EAX).
// The mocks of vf181 / vf194 return random junk in EAX (MockU32): the result of the function must not depend on it.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf102.cpp"

LAB_TEST(0x0047C560, 57, ZLNKOBJ_vf102) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = 0
    const Fn original = (Fn)0x0047C560;
    lab::MockVT vt;
    vt.set(181, (void*)&lab::MockU32<181, uint32_t>::fn);
    vt.set(194, (void*)&lab::MockU32<194>::fn);
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf102(self, nullptr); });
    }
}
