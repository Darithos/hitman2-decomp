// Differential test: FUN_0048a670 (0x0048A670) against the original code. A 16-bit argument is stored at [this+0x76]; EAX = (entry EAX & 0xFFFF0000) | (a1 & 0xFFFF).
// The original is entered with a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`; the full EAX and the object memory are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0048a670.cpp"

LAB_TEST(0x0048A670, 12, FUN_0048a670) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0048A670);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_0048a670(self, k, a1); });
    }
}
