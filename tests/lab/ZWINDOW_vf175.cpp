// Differential test: ZWINDOW_vf175 (0x004C41A0) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/ui/ZWINDOW_vf175.cpp"

LAB_TEST(0x004C41A0, 15, ZWINDOW_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C41A0;
    lab::MockVT vt;
    vt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return (uint32_t)h2::impl::ZWINDOW_vf175(self, nullptr, a, b); }, 0xFFu);
    }
}
