// Differential test: ZActor_vf348 (0x00469F20) against the original code, with a mock vtable for slot 130.
#include "lab.h"
#include "../../src/player/ZActor_vf348.cpp"

LAB_TEST(0x00469F20, 24, ZActor_vf348) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // EAX = the vf130 result (compared in full)
    const Fn original = (Fn)0x00469F20;
    lab::MockVT vt;
    vt.set(130, (void*)&lab::MockU32<130, const void*>::fn);        // scripted full 32-bit result: stored and returned
    alignas(16) uint8_t self[0x6C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf348(self, nullptr); });
    }
}
