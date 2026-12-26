// Differential test: ZCONTROL_vf198 (0x004BFC80) against the original code (only AL of the result is compared).
#include "lab.h"
#include "../../src/ui/ZCONTROL_vf198.cpp"

LAB_TEST(0x004BFC80, 21, ZCONTROL_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BFC80;
    lab::MockVT vt;
    vt.set(180, (void*)&lab::MockVoid<180, uint32_t>::fn);
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return (uint32_t)h2::impl::ZCONTROL_vf198(self, nullptr, unused); }, 0xFFu);
    }
}
