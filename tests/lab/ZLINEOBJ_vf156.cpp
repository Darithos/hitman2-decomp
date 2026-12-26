// Differential test: ZLINEOBJ_vf156 (0x004C0870) against the original code, with a mock vtable for slot 153 (its result reaches EAX, so it returns a scripted value).
#include "lab.h"
#include "../../src/engine/ZLINEOBJ_vf156.cpp"

LAB_TEST(0x004C0870, 31, ZLINEOBJ_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C0870;
    lab::MockVT vt;
    vt.set(153, (void*)&lab::MockU32<153>::fn);
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x128, 0);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZLINEOBJ_vf156(self, nullptr, v); });
    }
}
