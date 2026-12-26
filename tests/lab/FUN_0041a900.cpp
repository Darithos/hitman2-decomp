// Differential test: FUN_0041a900 (0x0041A900) against the original code: handle lookup through the pool object [this+4] (vtable slot 5, __thiscall RET 4) and the table [this+0x28].
//   Slot 5 of the pool is mocked with a mock that sets AL to zero / non-zero and fills bits 8..31 with random junk (only AL may be tested by the reimplementation).
//   The pool's mask ([pool+0x10]) is kept small so that (mask & handle) indexes inside the test table; handle 0 and a zero/non-zero AL are driven explicitly.
#include "lab.h"
#include "../../src/engine/FUN_0041a900.cpp"

namespace {
uint32_t __fastcall MockSlot5(void* self, void*, uint32_t a1) {
    lab::rec(5u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x100) ? 0u : ((r & 0xFF) | 1u));   // AL zero half of the time, else non-zero; bits 8..31 junk
}
} // namespace

LAB_TEST(0x0041A900, 58, FUN_0041a900) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041A900;
    lab::MockVT vt;
    vt.set(5, (void*)&MockSlot5);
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
        uint32_t handle = c.rng.u32();
        if (c.rng.below(8) == 0) handle = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, handle); }, [&] { return h2::impl::FUN_0041a900(self, nullptr, handle); });
    }
}
