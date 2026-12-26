// Differential test: ZAllocMany_vf196 (0x00461030) against the original code, with a mock vtable for slot 32.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf196.cpp"

LAB_TEST(0x00461030, 20, ZAllocMany_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00461030;
    lab::MockVT vt;
    vt.set(32, (void*)&lab::MockU32<32, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZAllocMany_vf196(self, nullptr, a); });
    }
}
