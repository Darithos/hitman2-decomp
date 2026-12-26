// Differential test: ZWINOBJSPRITEHOLDER_vf035 (0x005AEF60) against the original code, with a mock vtable on the object at this->0x24.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf035.cpp"

LAB_TEST(0x005AEF60, 29, ZWINOBJSPRITEHOLDER_vf035) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AEF60;
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockU32<5>::fn);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x24, (c.rng.below(3) == 0) ? nullptr : obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZWINOBJSPRITEHOLDER_vf035(self, nullptr); });
    }
}
