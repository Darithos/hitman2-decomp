// Differential test: ZROOM_vf219 (0x0044E4E0) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/engine/ZROOM_vf219.cpp"

LAB_TEST(0x0044E4E0, 14, ZROOM_vf219) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044E4E0;
    lab::MockVT vt;
    vt.set(214, (void*)&lab::MockU32<214>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZROOM_vf219(self, nullptr); }, 0xFFu);
    }
}
