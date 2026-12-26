// Differential test: ZTTFONT_vf151 (0x004C3D50) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/engine/ZTTFONT_vf151.cpp"

LAB_TEST(0x004C3D50, 21, ZTTFONT_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C3D50;
    lab::MockVT vt;
    vt.set(149, (void*)&lab::MockZ<149, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return (uint32_t)h2::impl::ZTTFONT_vf151(self, nullptr, a); }, 0xFFu);
    }
}
