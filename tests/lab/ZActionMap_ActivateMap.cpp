// Differential test: ZActionMap_ActivateMap (0x00409CC0) against the original code: byte [this+0x14] = 1; EAX = the caller's EAX on entry (random K via lab::EaxThunk, entryEax for ours).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZActionMap_ActivateMap.cpp"

LAB_TEST(0x00409CC0, 5, ZActionMap_ActivateMap) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00409CC0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionMap_ActivateMap(self, k); });
    }
}
