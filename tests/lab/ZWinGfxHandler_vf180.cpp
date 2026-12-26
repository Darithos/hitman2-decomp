// Differential test: ZWinGfxHandler_vf180 (0x004BC820) against the original code. Global fixture: 0x0068AD1C (a dword returned as is).
#include "lab.h"
#include "../../src/engine/ZWinGfxHandler_vf180.cpp"

LAB_TEST(0x004BC820, 6, ZWinGfxHandler_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BC820;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068AD1C, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 5 == 0) sc.setG<uint32_t>(0x0068AD1C, 0);         // boundary value
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWinGfxHandler_vf180(self, nullptr); });
    }
}
