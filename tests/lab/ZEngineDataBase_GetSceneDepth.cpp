// Differential test: ZEngineDataBase_GetSceneDepth (0x0041D080) against the original code. EAX compared in full (32 bits).
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetSceneDepth.cpp"

LAB_TEST(0x0041D080, 7, ZEngineDataBase_GetSceneDepth) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041D080;
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 5 == 0) lab::put32(self, 0x5D0F, (i & 8) ? 0u : ((i & 16) ? 0xFFFFFFFFu : 0x80000000u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_GetSceneDepth(self, nullptr); });
    }
}
