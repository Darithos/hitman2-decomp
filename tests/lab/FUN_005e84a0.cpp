// Differential test: FUN_005e84a0 (0x005E84A0) against the original code: __thiscall (this, p, a2), RET 8, no calls. Copies the 6-byte header {dword, word} of the record at p into this, stores a2 at
// this+0xE and p+6 at this+6, and computes this+0xA = p + 6 + 2 * (count | 1) with count = the word at this+4; EAX = that value. Word counts: 0, 1, 2, 3 (even / odd), 0xFFFF, random. The three instructions of the
// original's sign branch (0x005E84CC .. 0x005E84D0: `dec esi ; or esi,-2 ; inc esi`) are unreachable (the count is a zero-extended word, bit 31 is never set after `and esi,0x80000001`).
#include "lab.h"
#include "../../src/engine/FUN_005e84a0.cpp"

LAB_TEST(0x005E84A0, 67, FUN_005e84a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E84A0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t rec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        static const uint32_t cnts[] = {0, 1, 2, 3, 4, 7, 0xFFFE, 0xFFFF};
        uint32_t cnt = (c.rng.below(3) == 0) ? c.rng.u32() & 0xFFFFu : cnts[c.rng.below(8)];
        const uint32_t p = (uint32_t)(uintptr_t)rec + c.rng.below(4);
        rec[p - (uint32_t)(uintptr_t)rec + 4] = (uint8_t)cnt;
        rec[p - (uint32_t)(uintptr_t)rec + 5] = (uint8_t)(cnt >> 8);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p, a2); }, [&] { return h2::impl::FUN_005e84a0(self, nullptr, p, a2); });
    }
}
