// Differential test: FUN_005b2b40 (0x005B2B40) against the original code. __thiscall, no argument, plain RET; EAX = strlen(this->[0]) compared in full. The string lives in a separate
// random block, starts at a random offset and ends at a random position (length 0 .. 40; kept short because the traced original steps every `repne scasb` iteration).
#include "lab.h"
#include "../../src/engine/FUN_005b2b40.cpp"

LAB_TEST(0x005B2B40, 17, FUN_005b2b40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B2B40;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t str[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, str, sizeof str);
        for (int k = 0; k < 0x80; ++k) if (str[k] == 0) str[k] = 1;
        const uint32_t start = c.rng.below(0x20), len = c.rng.below(41);
        str[start + len] = 0;
        lab::putp(self, 0, str + start);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b2b40(self, nullptr); });
    }
}
