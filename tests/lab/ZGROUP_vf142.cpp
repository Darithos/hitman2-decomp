// Differential test: ZGROUP_vf142 (0x004410C0) against the original code, with a mock vtable for slot 169.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf142.cpp"

LAB_TEST(0x004410C0, 21, ZGROUP_vf142) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                        // EAX = the vf169 result
    const Fn original = (Fn)0x004410C0;
    lab::MockVT vt;
    vt.set(169, (void*)&lab::MockU32<169, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZGROUP_vf142(self, nullptr, a); });
    }
}
