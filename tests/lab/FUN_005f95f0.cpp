// Differential test: FUN_005f95f0 (0x005F95F0, give a handle-pool entry back) against the original code (__thiscall, one stack argument, RET 4; EAX = the argument). Random pool, idx over 0..0x7FF
// (both ends included): the entry link with the high bit, the new free-list head and the counter decrement are compared as post-state.
#include "lab.h"
#include "../../src/engine/FUN_005f95f0.cpp"

LAB_TEST(0x005F95F0, 25, FUN_005f95f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F95F0;
    static uint8_t pool[0x4010];
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        uint32_t idx;
        switch (c.rng.below(8)) {
            case 0: idx = 0; break;
            case 1: idx = 0x7FF; break;
            default: idx = c.rng.below(0x800); break;
        }
        if (c.rng.below(4) == 0) lab::put32(pool, 0, 0);                  // counter underflow
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool, idx); }, [&] { return h2::impl::FUN_005f95f0(pool, nullptr, idx); });
    }
}
