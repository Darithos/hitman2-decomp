// Differential test: ZItem_vf183 (0x004864F0) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/items/ZItem_vf183.cpp"

LAB_TEST(0x004864F0, 13, ZItem_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004864F0;
    lab::MockVT vt;
    vt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItem_vf183(self, nullptr); });
    }
}
