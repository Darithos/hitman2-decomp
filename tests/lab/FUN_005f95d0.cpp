// Differential test: FUN_005f95d0 (0x005F95D0, pop the first free handle-pool entry) against the original code (__thiscall, no argument, plain RET; EAX = the index). The pool is random bytes with
// this[1] (the free-list head) driven over 0..0x7FF including both ends, so the entry read, the AND 0x7FFFFFFF, the counter increment and the 0xFFFFFFFE marker are all compared.
#include "lab.h"
#include "../../src/engine/FUN_005f95d0.cpp"

LAB_TEST(0x005F95D0, 32, FUN_005f95d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F95D0;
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
        lab::put32(pool, 4, idx);
        if (c.rng.below(4) == 0) lab::put32(pool, 0, 0xFFFFFFFFu);        // counter wrap
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool); }, [&] { return h2::impl::FUN_005f95d0(pool, nullptr); });
    }
}
