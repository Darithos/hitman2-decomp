// Differential test: FUN_005261b0 (0x005261B0, __thiscall, no stack argument, plain RET, writes only AL of EAX) against the original code. The original is entered through lab::EaxThunk with a random EAX
// that is also passed as `entryEax`; the full EAX is compared. The hitman block at this+0xC is random; the post-state shows both byte stores (+0x11E0, +0x1174).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005261b0.cpp"

LAB_TEST(0x005261B0, 21, FUN_005261b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005261B0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t hm[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(self, 0x0C, hm);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005261b0(self, k); });
    }
}
