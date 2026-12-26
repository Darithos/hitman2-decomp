// Differential test: ZActor_vf384 (0x004648E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) holds a pointer to a mock sysinterface block
// (Scene::globalPtr); its flag dword at +0x189C is zero / non-zero. A null sysinterface cannot be driven (the original would fault at a null dereference).
#include "lab.h"
#include "../../src/player/ZActor_vf384.cpp"

LAB_TEST(0x004648E0, 25, ZActor_vf384) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004648E0;
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t sysif[0x2000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C64, sysif, sizeof sysif);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysif, sizeof sysif);
        if (c.rng.coin()) lab::put32(sysif, 0x189C, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf384(self, nullptr); });
    }
}
