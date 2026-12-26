// Differential test: FUN_0059ef00 (0x0059EF00, thiscall, RET 0xC) against the original code. No calls, no globals. self+0x37 = level n, self+0x53 / +0x59 point at two record tables (stride 22
// and 12) whose index words are kept small; link words are 0xFFFF about half of the time. The three level paths (n, n-1, other) are driven; EAX is compared in full (its high bits come from
// the address arithmetic, not from a clean 0/1).
#include "lab.h"
#include "../../src/engine/FUN_0059ef00.cpp"

LAB_TEST(0x0059EF00, 125, FUN_0059ef00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059EF00;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tabA[16 * 22 + 8];   // read through [self+0x53]
    alignas(16) uint8_t tabB[16 * 12 + 8];   // read through [self+0x59]
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tabA, sizeof tabA);
    sc.add(tabB, sizeof tabB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tabA, sizeof tabA);
        lab::fill(c.rng, tabB, sizeof tabB);
        for (int e = 0; e < 16; ++e) {
            const uint16_t link = c.rng.coin() ? 0xFFFF : (uint16_t)c.rng.u32();
            const uint16_t j1 = (uint16_t)c.rng.below(16), j2 = (uint16_t)c.rng.below(16);
            memcpy(tabA + e * 22 + 2, &link, 2);
            memcpy(tabA + e * 22 + 4, &j1, 2);
            const uint16_t link2 = c.rng.coin() ? 0xFFFF : (uint16_t)c.rng.u32();
            memcpy(tabB + e * 12 + 2, &link2, 2);
            memcpy(tabB + e * 12 + 4, &j2, 2);
        }
        lab::putp(self, 0x53, tabA);
        lab::putp(self, 0x59, tabB);
        const uint32_t n = c.rng.below(100);
        lab::put32(self, 0x37, n);
        uint32_t level = n;
        switch (c.rng.below(3)) { case 0: level = n; break; case 1: level = n - 1; break; default: level = c.rng.coin() ? n + 1 : c.rng.u32(); }
        const uint32_t idx = c.rng.below(16) | (c.rng.coin() ? 0 : (c.rng.u32() & 0xFFFF0000u));   // only the low word is used
        const uint32_t a0 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, idx, level); }, [&] { return h2::impl::FUN_0059ef00(self, nullptr, a0, idx, level); });
    }
}
