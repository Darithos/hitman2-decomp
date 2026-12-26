// Differential test: FUN_00583900 (0x00583900, no stack argument, plain RET, ECX never read) against the original code: `rep stosd` zeroes the 50-dword table at 0x006B5E68 (200 bytes, an
// address-of immediate) and 0x006B5F30 is set to 0. Both globals are declared as scene globals (random contents before each run, compared afterwards); EAX = 0 in full.
#include "lab.h"
#include "../../src/engine/FUN_00583900.cpp"

LAB_TEST(0x00583900, 22, FUN_00583900) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00583900;
    lab::Scene sc;
    sc.global(0x006B5E68, 0xC8);
    sc.global(0x006B5F30, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return h2::impl::FUN_00583900(ecxv, nullptr); });
    }
}
