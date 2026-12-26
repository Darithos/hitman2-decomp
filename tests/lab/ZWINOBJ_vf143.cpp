// Differential test: ZWINOBJ_vf143 (0x004BA220) against the original code, with a mock vtable for slot 131.
#include "lab.h"
#include "../../src/ui/ZWINOBJ_vf143.cpp"

LAB_TEST(0x004BA220, 36, ZWINOBJ_vf143) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // EAX = value when unchanged, else the result of the vf131 call
    const Fn original = (Fn)0x004BA220;
    lab::MockVT vt;
    vt.set(131, (void*)&lab::MockU32<131>::fn);
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t v = (c.rng.below(3) == 0) ? lab::get32(self, 0x20) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZWINOBJ_vf143(self, nullptr, v); });
    }
}
