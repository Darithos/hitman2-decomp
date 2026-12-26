// Differential test: FUN_005b3070 (0x005B3070) against the original code. __thiscall, no argument, plain RET; EAX = 0 on every path (compared in full); the string at this->[0] is
// lower-cased in place (post-state compared). Strings of 0..30 chars from an alphabet heavy in the boundary bytes ('@' 'A' 'Z' '[' 'a' 0x7F 0x80 0xC1 0xFF) so every compare edge is hit.
// (A string that overlaps its own pointer field is not driven.)
#include "lab.h"
#include "../../src/engine/FUN_005b3070.cpp"

LAB_TEST(0x005B3070, 62, FUN_005b3070) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B3070;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t str[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    static const uint8_t kB[] = {'@', 'A', 'B', 'M', 'Y', 'Z', '[', 'a', 'z', '0', ' ', 0x7F, 0x80, 0xC1, 0xDA, 0xFF, 'Q', 'x'};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, str, sizeof str);
        for (int k = 0; k < 0x80; ++k) str[k] = (c.rng.below(3) == 0) ? (uint8_t)(str[k] | 1) : kB[c.rng.below(sizeof kB)];
        const uint32_t start = c.rng.below(0x20), len = c.rng.below(31);
        str[start + len] = 0;
        lab::putp(self, 0, str + start);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b3070(self, nullptr); });
    }
}
