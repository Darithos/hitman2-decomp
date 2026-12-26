// Differential test: FUN_005b24a0 (0x005B24A0, __thiscall(other), RET 4) against the original code: a case-sensitive string compare of the C string at [this] with `other` returning
// 1 / 0xFFFFFF00 / 0 (full EAX compared). No calls, no globals. The strings come from a tiny alphabet (including bytes >= 0x80 for the unsigned compare), equal strings of every length
// 0..9 (odd and even: the original is unrolled by two), strings that differ at the first byte, in the middle, at the terminator (prefix of the other, both directions).
#include "lab.h"
#include "../../src/engine/FUN_005b24a0.cpp"

LAB_TEST(0x005B24A0, 79, FUN_005b24a0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B24A0;
    alignas(16) uint8_t self[16];
    alignas(16) uint8_t sa[32];
    alignas(16) uint8_t sb[32];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sa, sizeof sa);
    sc.add(sb, sizeof sb);
    static const uint8_t kAlpha[] = {'a', 'b', 0x7F, 0x80, 0xFF};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sa, sizeof sa);
        lab::fill(c.rng, sb, sizeof sb);
        const uint32_t la = c.rng.below(10);
        for (uint32_t k = 0; k < la; ++k) sa[k] = kAlpha[c.rng.below(sizeof kAlpha)];
        sa[la] = 0;
        uint32_t lb;
        switch (c.rng.below(4)) {
            case 0:                                          // identical
                lb = la;
                memcpy(sb, sa, la + 1);
                break;
            case 1: {                                        // identical up to a random position, then one differing byte
                lb = la;
                memcpy(sb, sa, la + 1);
                if (la) { const uint32_t p = c.rng.below(la); sb[p] = kAlpha[c.rng.below(sizeof kAlpha)]; }
                break;
            }
            case 2: {                                        // a prefix / an extension
                lb = c.rng.below(10);
                for (uint32_t k = 0; k < lb; ++k) sb[k] = (k < la) ? sa[k] : kAlpha[c.rng.below(sizeof kAlpha)];
                sb[lb] = 0;
                break;
            }
            default:
                lb = c.rng.below(10);
                for (uint32_t k = 0; k < lb; ++k) sb[k] = kAlpha[c.rng.below(sizeof kAlpha)];
                sb[lb] = 0;
                break;
        }
        lab::putp(self, 0, sa);
        const char* other = reinterpret_cast<const char*>(sb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::FUN_005b24a0(self, nullptr, other); });
    }
}
