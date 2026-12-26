// Differential test: ZEngineDataBase_GetGlobalCom (0x00422260) against the original code. Global fixture: 0x006A8C84 (a pointer-sized value, returned as is).
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetGlobalCom.cpp"

LAB_TEST(0x00422260, 6, ZEngineDataBase_GetGlobalCom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00422260;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C84);                                         // the global the function returns
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) sc.setG<uint32_t>(0x006A8C84, 0);          // the null case
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_GetGlobalCom(self, nullptr); });
    }
}
