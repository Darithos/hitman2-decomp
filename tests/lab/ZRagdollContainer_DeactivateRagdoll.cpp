// Differential test: ZRagdollContainer_DeactivateRagdoll (0x006132E0) against the original code (__thiscall, one stack argument, RET 4). Fields: +0x1C count, +0x20 base, +0x24 current-entry
// pointer (its byte +0x15 is cleared when the argument equals it), +0x28 pointer to a dword table. The argument is driven to: the current pointer exactly, base + k*479 + r for k in -3..14 and
// r around the 479 boundaries (negative quotients, the `js` path, the `jge` path with positive / negative / zero counts), and random values. Full EAX compared.
#include "lab.h"
#include "../../src/items/ZRagdollContainer_DeactivateRagdoll.cpp"

LAB_TEST(0x006132E0, 60, ZRagdollContainer_DeactivateRagdoll) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x006132E0;
    alignas(16) uint8_t self[0x40], cur[0x40], table[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cur, sizeof cur);
    sc.add(table, sizeof table);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cur, sizeof cur);
        lab::fill(c.rng, table, sizeof table);
        lab::putp(self, 0x24, cur);
        lab::putp(self, 0x28, table);
        const uint32_t base = c.rng.u32();
        lab::put32(self, 0x20, base);
        const uint32_t cnt = (c.rng.below(10) == 0) ? (uint32_t)(-(int32_t)c.rng.below(4)) : c.rng.below(0x21);
        lab::put32(self, 0x1C, cnt);
        uint32_t arg;
        switch (c.rng.below(5)) {
            case 0: arg = (uint32_t)(uintptr_t)cur; break;
            case 1: arg = c.rng.u32(); break;
            default: {
                const int32_t k = (int32_t)c.rng.below(19) - 3;
                const int32_t r = (c.rng.below(2) == 0) ? (int32_t)c.rng.below(960) - 480 : (int32_t)c.rng.below(5) - 2 + 479 * (int32_t)c.rng.below(2);
                arg = base + (uint32_t)(k * 479 + r);
                break;
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZRagdollContainer_DeactivateRagdoll(self, nullptr, arg); });
    }
}
