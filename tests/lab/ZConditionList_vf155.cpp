// Differential test: ZConditionList_vf155 (0x0046DDC0) against the original code.
#include "lab.h"
#include "../../src/engine/ZConditionList_vf155.cpp"

LAB_TEST(0x0046DDC0, 78, ZConditionList_vf155) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);             // EAX: 0 / count / address of the matched record's +0x04 (same buffer for both runs, compared by value)
    const Fn original = (Fn)0x0046DDC0;
    alignas(16) uint8_t self[0x70], recs[16 * 10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        int32_t count = (int32_t)c.rng.below(10);                  // 0 .. 9
        if (c.rng.below(8) == 0) count = -(int32_t)c.rng.below(3);  // zero / negative: signed compare returns
        lab::put32(self, 0x56, (uint32_t)count);
        lab::putp(self, 0x5A, recs);
        for (int k = 0; k < 10; ++k) lab::put32(recs, 16 * k + 0xC, c.rng.below(5));    // few distinct keys: the first match wins
        const uint32_t key = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(6);
        lab::Both(c, sc, 0, [&] { return original(self, key); }, [&] { return h2::impl::ZConditionList_vf155(self, nullptr, key); });
    }
}
