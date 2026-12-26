// Differential test: FUN_005eec80 (0x005EEC80, __thiscall(a1, a2), RET 8) against the original code. this+0x4A04 -> data block base (base[0] = 0x40 = offset of the header; header+0x10 = signed record
// count, header+0x28 = offset of the offset list (0x80); the list holds up to 6 record offsets (record i at 0x100 + 0x20*i: id1 at +0xC, id2 at +0x10, value at +8). Record ids and the arguments come
// from a tiny pool so both orders of the match, the first-match rule, no-match, a == 0 / b == 0, a null table, count 0 / negative are all driven. EAX (0 or the record value) compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005eec80.cpp"

LAB_TEST(0x005EEC80, 133, FUN_005eec80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005EEC80;
    alignas(16) uint8_t self[0x4B00];
    alignas(16) uint8_t base[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(base, sizeof base);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, base, sizeof base);
        lab::putp(self, 0x4A04, c.rng.below(40) == 0 ? nullptr : base);
        lab::put32(base, 0, 0x40);
        static const int32_t counts[] = {0, 1, 2, 3, 4, 5, 6, -1, 6, 3};
        lab::put32(base, 0x40 + 0x10, (uint32_t)counts[c.rng.below(10)]);
        lab::put32(base, 0x40 + 0x28, 0x80);
        for (uint32_t r = 0; r < 6; ++r) {
            lab::put32(base, 0x80 + 4 * r, 0x100 + 0x20 * r);
            lab::put32(base, 0x100 + 0x20 * r + 0xC, 1 + c.rng.below(3));
            lab::put32(base, 0x100 + 0x20 * r + 0x10, 1 + c.rng.below(3));
        }
        uint32_t a1 = 1 + c.rng.below(3), a2 = 1 + c.rng.below(3);
        switch (c.rng.below(12)) {
            case 0: a1 = 0; break;
            case 1: a2 = 0; break;
            case 2: a1 = 9; break;                                       // not in the pool: no match
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::FUN_005eec80(self, nullptr, a1, a2); });
    }
}
