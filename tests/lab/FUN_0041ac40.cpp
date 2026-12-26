// Differential test: FUN_0041ac40 (0x0041AC40) against the original code: slot 1 of the pool [this+4] (no arguments) gives the handle index, the value is stored in
//   [this+0x28][(pool->mask & index)*4] and the index is returned (full EAX). The pool's mask is kept small so the index stays inside the 0x400 byte test table.
#include "lab.h"
#include "../../src/engine/FUN_0041ac40.cpp"

LAB_TEST(0x0041AC40, 33, FUN_0041ac40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041AC40;
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockU32<1>::fn);                        // its result is the returned EAX
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t pool[0x40];
    alignas(16) uint8_t tbl[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(self, 4, pool);
        lab::putp(self, 0x28, tbl);
        lab::putp(pool, 0, vt.slot);
        lab::put32(pool, 0x10, c.rng.u32() & ((1u << c.rng.below(8)) - 1u));
        const uint32_t value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value); }, [&] { return h2::impl::FUN_0041ac40(self, nullptr, value); });
    }
}
