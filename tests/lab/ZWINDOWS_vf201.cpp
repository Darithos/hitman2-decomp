// Differential test: ZWINDOWS_vf201 (0x004BE180) against the original code, with a mock vtable for slot 200 (arguments are full dwords, no masking).
#include "lab.h"
#include "../../src/ui/ZWINDOWS_vf201.cpp"

LAB_TEST(0x004BE180, 36, ZWINDOWS_vf201) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BE180;
    lab::MockVT vt;
    vt.set(200, (void*)&lab::MockU32<200, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZWINDOWS_vf201(self, nullptr, a, b, d); });
    }
}
