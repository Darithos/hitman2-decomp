// Differential test: ZConditionList_vf149 (0x0046DD70) against the original code. EAX compared in full (32 bits) with a random caller EAX supplied through lab::EaxThunk.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZConditionList_vf149.cpp"

LAB_TEST(0x0046DD70, 10, ZConditionList_vf149) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0046DD70);
    const Fn original = th.as<Fn>();
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        uint32_t a0 = c.rng.u32();
        if (i % 7 == 0) a0 = (i & 8) ? 0u : 0xFFFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0); }, [&] { return h2::impl::ZConditionList_vf149(self, k, a0); });
    }
}
