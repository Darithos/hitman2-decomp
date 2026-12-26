// Differential test: FUN_00614b90 (0x00614B90) against the original code (__thiscall, no stack argument, plain RET): writes a settings block at this+0x14..0x26 and only AL of EAX
// (`mov al,1`), so the original is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`) and all 32 bits are compared. The block is random-filled first so every
// store (including the unaligned dwords) must hit the same bytes.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00614b90.cpp"

LAB_TEST(0x00614B90, 37, FUN_00614b90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00614B90);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00614b90(self, k); });
    }
}
