// Differential test: ZHM2BaseCamera_UpdateCameraPosition (0x004EEBB0, `xor al,al ; ret 12`): EAX = entry EAX with AL cleared, compared in full (the original runs through lab::EaxThunk with a random
// entry EAX, passed as `entryEax` too). Nothing is read or written; the three stack arguments are popped by the traced return.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHM2BaseCamera_UpdateCameraPosition.cpp"

LAB_TEST(0x004EEBB0, 5, ZHM2BaseCamera_UpdateCameraPosition) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x004EEBB0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZHM2BaseCamera_UpdateCameraPosition(self, k, a1, a2, a3); });
    }
}
