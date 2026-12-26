// Differential test: FUN_005bf820 (0x005BF820): pure function of ECX (plain RET, no stack arguments). Special values and random flag words with the tested bits forced.
#include "lab.h"
#include "../../src/engine/FUN_005bf820.cpp"

LAB_TEST(0x005BF820, 78, FUN_005bf820) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, void*);
    const Fn original = (Fn)0x005BF820;
    lab::Scene sc;
    static const uint32_t special[] = {0x200015u, 0x20001Cu, 0x200012u, 0x200000u, 0x100000u, 0x300012u, 0x800000u, 0u, 0xFFFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        uint32_t v = c.rng.u32();
        switch (c.rng.u32() % 6u) {
        case 0: v = special[c.rng.u32() % 9u]; break;
        case 1: v |= 0x200000u; break;
        case 2: v = (v | 0x100000u) & ~0x200000u; break;
        case 3: v &= ~0x300000u; break;
        default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(v, nullptr); }, [&] { return h2::impl::FUN_005bf820(v, nullptr); });
    }
}
