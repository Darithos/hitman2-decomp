// Differential test: ZScrollbar_vf207 (0x004C0210) against the original code, with a mock vtable for slot 205.
#include "lab.h"
#include "../../src/engine/ZScrollbar_vf207.cpp"

LAB_TEST(0x004C0210, 21, ZScrollbar_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C0210;
    lab::MockVT vt;
    vt.set(205, (void*)&lab::MockU32<205>::fn);
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZScrollbar_vf207(self, nullptr, v); });
    }
}
