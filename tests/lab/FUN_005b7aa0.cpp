// Differential test: FUN_005b7aa0 (0x005B7AA0, __thiscall, one stack argument `delta`, RET 4) against the original code. No calls, no global access (0x006A537C is returned as an address).
// Ring buffer of 1000 dwords at this+0xF, index [this+0xFAF], cursor [this+0xFB3]. Driven: delta 0 (returns this+0x1007), |cursor+delta| at the +-1000 limits and beyond (both bounds
// reject), index values that wrap below 0 and above 999 (both normalisation branches, also by huge values), and random fields. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b7aa0.cpp"

LAB_TEST(0x005B7AA0, 143, FUN_005b7aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005B7AA0;
    alignas(16) uint8_t self[0x1100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        int32_t cur, delta, idx;
        switch (c.rng.below(8)) {
            case 0: cur = (int32_t)c.rng.below(2001) - 1000; delta = 0; break;
            case 1: cur = 1000; delta = (int32_t)c.rng.below(3); break;                                  // 1000 (ok) / 1001 / 1002 (reject)
            case 2: cur = -1000; delta = -(int32_t)c.rng.below(3); break;                                // -1000 (ok) / -1001 / -1002 (reject)
            case 3: cur = (int32_t)c.rng.u32(); delta = (int32_t)c.rng.u32(); break;                     // random
            default: cur = (int32_t)c.rng.below(1200) - 600; delta = (int32_t)c.rng.below(1200) - 600; break;
        }
        switch (c.rng.below(6)) {
            case 0: idx = (int32_t)c.rng.below(1000); break;
            case 1: idx = (int32_t)c.rng.below(3000) - 1500; break;
            case 2: idx = (int32_t)c.rng.u32(); break;
            case 3: idx = 999 - cur - delta; break;                                                      // index sum exactly 999
            case 4: idx = 1000 - cur - delta; break;                                                     // exactly 1000
            default: idx = -cur - delta - 1 + (int32_t)c.rng.below(3); break;                            // around -1 / 0 / 1
        }
        lab::put32(self, 0xFB3, (uint32_t)cur);
        lab::put32(self, 0xFAF, (uint32_t)idx);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, delta); }, [&] { return h2::impl::FUN_005b7aa0(self, nullptr, delta); });
    }
}
