// Differential test: ZHITMAN2_vf359 (0x0051AEB0), a jump-table switch on the byte rec[0] (10 table entries, >9 -> 0) with a flag byte rec[1] on the tags 0, 1, 2, 5, 8. Every selector value
// 0..15 (and random bytes above) is driven, each with flag zero and non-zero (and with random surrounding bytes), so every table target and both branches of each flag test run. The returned
// EAX (an address of a .data block or 0) is compared in full. The function pops 3 stack arguments (RET 12); the 2nd and 3rd are random junk.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf359.cpp"

LAB_TEST(0x0051AEB0, 103, ZHITMAN2_vf359) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051AEB0;
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t rec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 5120; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        rec[0] = (uint8_t)((i < 2048) ? (i / 8) & 15 : (c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(12)));
        rec[1] = (i & 1) ? 0 : (uint8_t)(1 + c.rng.below(255));
        if (c.rng.below(5) == 0) rec[1] = (uint8_t)c.rng.u32();
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        void* thisv = (i & 2) ? (void*)self : (void*)(uintptr_t)c.rng.u32();      // ECX is overwritten by the original's first instruction
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisv, rec, a2, a3); }, [&] { return h2::impl::ZHITMAN2_vf359(thisv, nullptr, rec, a2, a3); });
    }
}
