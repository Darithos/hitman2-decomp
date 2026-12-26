// Differential test: FUN_0040bd50 (0x0040BD50) against the original code. __fastcall(ECX = index, EDX = value), no stack arguments; writes the byte at 0x0068344C + ECX.
// 16 bytes of the table are declared and every index 0..15 is driven (EDX has random upper bits: only DL is stored). EAX is the caller's: void, only the table is compared.
#include "lab.h"
#include "../../src/engine/FUN_0040bd50.cpp"

LAB_TEST(0x0040BD50, 7, FUN_0040bd50) {
    typedef void(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x0040BD50;
    lab::Scene sc;
    sc.global(0x0068344C, 16);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t idx = c.rng.below(16), v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { original(idx, v); }, [&] { h2::impl::FUN_0040bd50(idx, v); });
    }
}
