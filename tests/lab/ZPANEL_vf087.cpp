// Differential test: ZPANEL_vf087 (0x004C0E30) against the original code, with mock vtables for this and the object vf9 returns.
#include "lab.h"
#include "../../src/engine/ZPANEL_vf087.cpp"

LAB_TEST(0x004C0E30, 32, ZPANEL_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C0E30;
    lab::MockVT vtThis, vtObj;
    vtThis.set(9, (void*)&lab::MockPtr<9>::fn);
    vtObj.set(70, (void*)&lab::MockVoid<70, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZPANEL_vf087(self, nullptr, a, b); });
    }
}
