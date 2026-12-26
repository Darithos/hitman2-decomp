// Differential test: ZActor_vf374 (0x004699F0) against the original code, with a mock vtable for slot 70.
#include "lab.h"
#include "../../src/player/ZActor_vf374.cpp"

LAB_TEST(0x004699F0, 28, ZActor_vf374) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX = the result of the vf70 call (compared in full)
    const Fn original = (Fn)0x004699F0;
    lab::MockVT vt;
    vt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);   // scripted full 32-bit result: reaches EAX
    alignas(16) uint8_t self[0x540];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZActor_vf374(self, nullptr, a); });
    }
}
