// Differential test: FUN_004d2860 (0x004D2860, __thiscall, one stack argument that is not used, RET 4) against the original code. The function never writes EAX, so the original is called
// through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the dword at this+0x2A8 must be cleared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004d2860.cpp"

LAB_TEST(0x004D2860, 13, FUN_004d2860) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004D2860);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        const uint32_t a = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004d2860(self, k, a); });
    }
}
