// Differential test: FUN_0057dd90 (0x0057DD90, no arguments, plain RET) against the original code: `rep stosd` zeroes the 50-dword table at 0x006B5C80 (200 bytes, an address-of immediate) and
// 0x006B5D48 is set to 0. Both globals are declared as scene globals (random contents before each run, compared afterwards); EAX = 0 in full.
#include "lab.h"
#include "../../src/engine/FUN_0057dd90.cpp"

LAB_TEST(0x0057DD90, 22, FUN_0057dd90) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0057DD90;
    lab::Scene sc;
    sc.global(0x006B5C80, 0xC8);
    sc.global(0x006B5D48, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0057dd90(); });
    }
}
