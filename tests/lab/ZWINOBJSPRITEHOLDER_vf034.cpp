// Differential test: ZWINOBJSPRITEHOLDER_vf034 (0x005AEFC0) against the original code, with a mock vtable on the object at this->0x24.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf034.cpp"

LAB_TEST(0x005AEFC0, 39, ZWINOBJSPRITEHOLDER_vf034) {
    typedef uint32_t(__thiscall * Fn)(void*);                     // EAX = vf0 result, or the caller's EAX when the object is null
    lab::EaxThunk th(0x005AEFC0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x24, (c.rng.below(3) == 0) ? nullptr : obj);
        const uint32_t k = c.rng.u32();                            // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf034(self, k); });
    }
}
