// Differential test: ZGEOM_vf072 (0x0043E420) against the original code, with a mock vtable on the target object.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf072.cpp"

LAB_TEST(0x0043E420, 57, ZGEOM_vf072) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);        // EAX = the vf67 result
    const Fn original = (Fn)0x0043E420;
    lab::MockVT vt;
    vt.set(87, (void*)&lab::MockVoid<87, uint32_t, uint32_t>::fn);
    vt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, const void*>::fn);
    alignas(16) uint8_t self[0x40], target[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target, a, b); }, [&] { return h2::impl::ZGEOM_vf072(self, nullptr, target, a, b); });
    }
}
