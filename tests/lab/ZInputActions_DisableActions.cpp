// Differential test: ZInputActions_DisableActions (0x00409560) against the original code: `inc [this+0x1214]; ret`. EAX is never written, so the original returns the caller's EAX:
// it is entered through lab::EaxThunk with a random K and ours gets the same K as `entryEax`; the counter (boundary values 0, 1, 0xFFFFFFFF, 0x80000000) is compared as block memory.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputActions_DisableActions.cpp"

LAB_TEST(0x00409560, 7, ZInputActions_DisableActions) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00409560);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1240];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kCnt[] = {0u, 1u, 2u, 0xFFFFFFFFu, 0x80000000u, 0x80000001u, 0x7FFFFFFFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x1214, c.rng.below(2) == 0 ? c.rng.u32() : kCnt[c.rng.below(sizeof kCnt / sizeof kCnt[0])]);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZInputActions_DisableActions(self, k); });
    }
}
