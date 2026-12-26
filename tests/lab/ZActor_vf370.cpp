// Differential test: ZActor_vf370 (0x00469970) against the original code, with a mock vtable for slot 70 (it returns a scripted 32-bit value, which must come back in EAX).
#include "lab.h"
#include "../../src/player/ZActor_vf370.cpp"

LAB_TEST(0x00469970, 28, ZActor_vf370) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);            // EAX = the vf70 result (compared in full)
    const Fn original = (Fn)0x00469970;
    lab::MockVT vt;
    vt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x540];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZActor_vf370(self, nullptr, a); });
    }
}
