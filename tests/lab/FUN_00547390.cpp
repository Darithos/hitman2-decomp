// Differential test: FUN_00547390 (0x00547390) against the original code: `mov al,[esp+4] ; mov [ecx+0x59],al ; ret 4`. The original is entered with a chosen EAX (lab::EaxThunk), the
// reimplementation gets the same value as entryEax; the full EAX and the written byte are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00547390.cpp"

LAB_TEST(0x00547390, 10, FUN_00547390) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00547390);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00547390(self, k, a1); });
    }
}
