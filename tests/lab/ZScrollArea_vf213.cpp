// Differential test: ZScrollArea_vf213 (0x004C2240) against the original code, with a mock vtable for slots 210 and 211.
// EAX at the RET = the result of the vf211 call (scripted full 32-bit value, compared in full); the vf210 result is overwritten and stays a void mock.
#include "lab.h"
#include "../../src/engine/ZScrollArea_vf213.cpp"

LAB_TEST(0x004C2240, 46, ZScrollArea_vf213) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x004C2240;
    lab::MockVT vt;
    vt.set(210, (void*)&lab::MockVoid<210, const void*>::fn);
    vt.set(211, (void*)&lab::MockU32<211>::fn);
    alignas(16) uint8_t self[0xC0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0xA8, (c.rng.below(3) == 0) ? nullptr : obj);
        const uint32_t m = c.rng.below(3);
        const int32_t v = (m == 0) ? (int32_t)c.rng.u32() : (int32_t)c.rng.below(100000) - 50000;      // full range ints (rounded when above 2^24) and small ones
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZScrollArea_vf213(self, nullptr, v); });
    }
}
