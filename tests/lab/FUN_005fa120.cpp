// Differential test: FUN_005fa120 (0x005FA120) against the original code (__thiscall, no argument, plain RET). The original never writes EAX, so the caller's EAX comes back: it is
// called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. Writes: the dword at this+0x8021 (unaligned) and the globals
// 0x006CB068 / 0x006CB06C (declared, randomised, compared).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fa120.cpp"

LAB_TEST(0x005FA120, 31, FUN_005fa120) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005FA120);
    const Fn original = th.as<Fn>();
    alignas(16) static uint8_t self[0x8040];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006CB068, 8);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x8000, 0x40);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa120(self, k); });
    }
}
