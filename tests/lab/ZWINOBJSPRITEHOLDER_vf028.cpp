// Differential test: ZWINOBJSPRITEHOLDER_vf028 (0x0041BBE0) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf028.cpp"

LAB_TEST(0x0041BBE0, 32, ZWINOBJSPRITEHOLDER_vf028) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041BBE0;
    enum { kN = 6 };
    alignas(16) uint8_t self[0xA10], pool[kN][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        for (int n = 0; n < kN; ++n) {
            lab::put32(pool[n], 0, c.rng.below(5));                                    // few distinct keys: duplicates, first match wins
            lab::put32(pool[n], 0x10, (n + 1 < kN && c.rng.below(6) != 0) ? (uint32_t)(uintptr_t)pool[n + 1 + c.rng.below(kN - 1 - n)] : 0u);
        }
        lab::put32(self, 0xA04, c.rng.below(6) == 0 ? 0u : (uint32_t)(uintptr_t)pool[c.rng.below(kN)]);
        const uint32_t key = c.rng.below(7);                                           // 5 and 6 never occur: not found
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(self, key); });
        sc.keepOrig();
        const uint32_t m = (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf028(self, nullptr, key);
        c.eq32(o, m, "return");
        sc.compare(c, "post-state");
    }
}
