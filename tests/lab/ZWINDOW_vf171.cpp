// Differential test: ZWINDOW_vf171 (0x004C4150) against the original code; the logged flag dword includes the upper bytes of the record's value.
#include "lab.h"
#include "../../src/ui/ZWINDOW_vf171.cpp"

LAB_TEST(0x004C4150, 80, ZWINDOW_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004C4150;
    lab::MockVT vt;
    vt.set(175, (void*)&lab::MockU32<175, uint32_t, uint32_t>::fn);
    vt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], ev[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(5);
        lab::put32(ev, 4, (k <= 1) ? 0x100u : (k <= 3) ? 0x200u : c.rng.u32());
        if (c.rng.below(4) == 0) lab::put32(ev, 0xC, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ev); }, [&] { return h2::impl::ZWINDOW_vf171(self, nullptr, ev); });
    }
}
