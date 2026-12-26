// Differential test: ZEngineDataBase_SetOnlyEventUpdate (0x00401580) against the original code. EAX compared in full (32 bits).
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_SetOnlyEventUpdate.cpp"

LAB_TEST(0x00401580, 13, ZEngineDataBase_SetOnlyEventUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00401580;
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a0 = c.rng.u32();
        if (i % 7 == 0) a0 = (i & 8) ? 0u : 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0); }, [&] { return h2::impl::ZEngineDataBase_SetOnlyEventUpdate(self, nullptr, a0); });
    }
}
