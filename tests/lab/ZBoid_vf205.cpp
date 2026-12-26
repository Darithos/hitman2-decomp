// Differential test: ZBoid_vf205 (0x004F6370) against the original code, with a mock vtable for slots 211 and 63.
#include "lab.h"
#include "../../src/engine/ZBoid_vf205.cpp"

LAB_TEST(0x004F6370, 35, ZBoid_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the result of the vf63 call
    const Fn original = (Fn)0x004F6370;
    lab::MockVT vt;
    vt.set(211, (void*)&lab::MockVoid<211>::fn);
    vt.set(63, (void*)&lab::MockU32<63, uint32_t>::fn);
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBoid_vf205(self, nullptr); });
    }
}
