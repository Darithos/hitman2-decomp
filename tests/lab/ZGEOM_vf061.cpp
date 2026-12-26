// Differential test: ZGEOM_vf061 (0x0043DA30) against the original code, with a mock vtable whose slot 60 returns one of a few objects (or null).
#include "lab.h"
#include "../../src/engine/ZGEOM_vf061.cpp"

LAB_TEST(0x0043DA30, 32, ZGEOM_vf061) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);                  // EAX = the vf60 result (o1 / o2 / null: the same blocks for both runs, so compared by value)
    const Fn original = (Fn)0x0043DA30;
    lab::MockVT vt;
    vt.set(60, (void*)&lab::MockPtr<60, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], o1[0x20], o2[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    lab::g_retPtrs = {nullptr, o1, o2};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZGEOM_vf061(self, nullptr, a, b); });
    }
}
