// Differential test: FUN_0057a500 (0x0057A500, no arguments, plain RET) against the original code: `rep stosd` zeroes the 50-dword table at 0x006B5AD8 (200 bytes, an address-of
// immediate) and 0x006B5BA0 is set to 0. Both globals are declared as scene globals (random contents before each run, compared afterwards); EAX = 0 in full.
#include "lab.h"
#include "../../src/engine/FUN_0057a500.cpp"

LAB_TEST(0x0057A500, 22, FUN_0057a500) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0057A500;
    lab::Scene sc;
    sc.global(0x006B5AD8, 0xC8);
    sc.global(0x006B5BA0, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0057a500(); });
    }
}
