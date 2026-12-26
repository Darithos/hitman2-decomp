// Differential test: ZGEOM_vf070 (0x0043E4A0) against the original code, with a mock vtable on this.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf070.cpp"

LAB_TEST(0x0043E4A0, 53, ZGEOM_vf070) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);     // EAX = the vf67 result
    const Fn original = (Fn)0x0043E4A0;
    lab::MockVT vt;
    vt.set(87, (void*)&lab::MockVoid<87, uint32_t, uint32_t>::fn);
    vt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::ZGEOM_vf070(self, nullptr, a, b, cc); });
    }
}
