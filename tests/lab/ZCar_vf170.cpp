// Differential test: ZCar_vf170 (0x00590280) against the original code; the logged argument dword includes the stale upper bytes.
#include "lab.h"
#include "../../src/player/ZCar_vf170.cpp"

LAB_TEST(0x00590280, 40, ZCar_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the result of the vf204 call
    const Fn original = (Fn)0x00590280;
    lab::MockVT vt;
    vt.set(204, (void*)&lab::MockU32<204, uint32_t>::fn);
    alignas(16) uint8_t self[0x1050];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x103B, 1);      // exactly 1 -> the flag is 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCar_vf170(self, nullptr); });
    }
}
