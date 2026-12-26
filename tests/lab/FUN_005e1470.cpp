// Differential test: FUN_005e1470 (0x005E1470, no arguments, plain RET) against the original code: `rep stosd` zeroes the 50-dword table at 0x006C6F78 (200 bytes, an address-of immediate) and
// 0x006C7040 is set to 0. Both globals are declared as scene globals (random contents before each run, compared afterwards); EAX = 0 in full.
#include "lab.h"
#include "../../src/engine/FUN_005e1470.cpp"

LAB_TEST(0x005E1470, 22, FUN_005e1470) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x005E1470;
    lab::Scene sc;
    sc.global(0x006C6F78, 0xC8);
    sc.global(0x006C7040, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005e1470(); });
    }
}
