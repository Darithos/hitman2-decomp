// Differential test: ZEngineDataBase_UnlockMinMax (0x0041CDB0) against the original code. EAX compared in full (32 bits) with a random caller EAX supplied through lab::EaxThunk.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_UnlockMinMax.cpp"

LAB_TEST(0x0041CDB0, 7, ZEngineDataBase_UnlockMinMax) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041CDB0);
    const Fn original = th.as<Fn>();
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 5 == 0) lab::put32(self, 0xBB3, (i & 8) ? 0u : ((i & 16) ? 0xFFFFFFFFu : ((i & 32) ? 0x7FFFFFFFu : 0x80000000u)));
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_UnlockMinMax(self, k); });
    }
}
