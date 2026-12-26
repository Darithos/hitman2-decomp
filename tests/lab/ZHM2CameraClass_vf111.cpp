// Differential test: ZHM2CameraClass_vf111 (0x004ED260) against the original code, with a mock vtable on the other object.
// The mock of slot 115 (MockBool) returns AL = 0/1 with RANDOM junk in the upper 24 bits; the function's EAX is that full value, compared in all 32 bits.
#include "lab.h"
#include "../../src/engine/ZHM2CameraClass_vf111.cpp"

LAB_TEST(0x004ED260, 44, ZHM2CameraClass_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);          // EAX = the full result of other.vf115(0x400424)
    const Fn original = (Fn)0x004ED260;
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    alignas(16) uint8_t self[0x1B0], other[0x1B0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(other, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZHM2CameraClass_vf111(self, nullptr, other); });
    }
}
