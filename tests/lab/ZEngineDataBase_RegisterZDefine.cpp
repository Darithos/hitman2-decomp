// Differential test: ZEngineDataBase_RegisterZDefine (0x00418C50) against the original code. EAX compared in full (32 bits) with a random caller EAX supplied through lab::EaxThunk.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_RegisterZDefine.cpp"

LAB_TEST(0x00418C50, 3, ZEngineDataBase_RegisterZDefine) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00418C50);
    const Fn original = th.as<Fn>();
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        uint32_t a0 = c.rng.u32();
        uint32_t a1 = c.rng.u32();
        uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZEngineDataBase_RegisterZDefine(self, k, a0, a1, a2); });
    }
}
