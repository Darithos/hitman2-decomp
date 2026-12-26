// Differential test: ZLNKOBJ_vf163 (0x0047CAF0) against the original code, with a mock vtable for slots 162 and 39.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf163.cpp"

LAB_TEST(0x0047CAF0, 41, ZLNKOBJ_vf163) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = result of the vf39 call
    const Fn original = (Fn)0x0047CAF0;
    lab::MockVT vt;
    vt.set(162, (void*)&lab::MockVoid<162, uint32_t, uint32_t>::fn);   // result dropped
    vt.set(39, (void*)&lab::MockU32<39, uint32_t, uint32_t>::fn);      // result reaches EAX
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZLNKOBJ_vf163(self, nullptr, a, b); });
    }
}
