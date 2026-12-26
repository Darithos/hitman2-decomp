// Differential test: ZWINOBJ_vf138 (0x004BA0C0) against the original code, with a mock vtable for slots 147 and 136.
#include "lab.h"
#include "../../src/ui/ZWINOBJ_vf138.cpp"

LAB_TEST(0x004BA0C0, 26, ZWINOBJ_vf138) {
    typedef uint32_t(__thiscall * Fn)(void*);   // EAX = the result of the vf136 call
    const Fn original = (Fn)0x004BA0C0;
    lab::MockVT vt;
    vt.set(147, (void*)&lab::MockU32<147>::fn);                          // no stack argument (RET)
    vt.set(136, (void*)&lab::MockU32<136, uint32_t, uint32_t>::fn);      // (r, -1), RET 8
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJ_vf138(self, nullptr); });
    }
}
