// Differential test: FUN_00596a40 (0x00596A40, three dword stores at the packed offsets +0x29 / +0x2D / +0x31, __thiscall, plain RET) against the original code. The original never writes EAX:
// it is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the object (random bytes) is compared afterwards.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00596a40.cpp"

LAB_TEST(0x00596A40, 22, FUN_00596a40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00596A40);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00596a40(self, k); });
    }
}
