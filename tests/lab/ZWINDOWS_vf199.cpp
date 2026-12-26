// Differential test: ZWINDOWS_vf199 (0x004BD150) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/ui/ZWINDOWS_vf199.cpp"

LAB_TEST(0x004BD150, 40, ZWINDOWS_vf199) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BD150;
    lab::MockVT vt;
    vt.set(198, (void*)&lab::MockVoid<198, uint32_t>::fn);
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t v = c.rng.u32();                            // only the low byte is stored
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return (uint32_t)h2::impl::ZWINDOWS_vf199(self, nullptr, v); }, 0xFFu);
    }
}
