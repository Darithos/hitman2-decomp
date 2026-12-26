// Differential test: ZCAMERA_vf135 (0x00431150) against the original code, with full-range int results (float rounding included).
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf135.cpp"

LAB_TEST(0x00431150, 55, ZCAMERA_vf135) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // EAX = the result of the last call (vf45)
    const Fn original = (Fn)0x00431150;
    lab::MockVT vt;
    vt.set(44, (void*)&lab::MockU32<44>::fn);                      // full-range ints: values above 2^24 are rounded when converted to float
    vt.set(45, (void*)&lab::MockU32<45>::fn);
    alignas(16) uint8_t self[0x60], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZCAMERA_vf135(self, nullptr, obj); });
    }
}
