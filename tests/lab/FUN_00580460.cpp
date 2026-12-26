// Differential test: FUN_00580460 (0x00580460, no stack argument, plain RET, ECX never read) against the original code: `rep stosd` zeroes the 50-dword table at 0x006B5D98 (200 bytes, an
// address-of immediate) and 0x006B5E60 is set to 0. Both globals are declared as scene globals (random contents before each run, compared afterwards); EAX = 0 in full.
#include "lab.h"
#include "../../src/engine/FUN_00580460.cpp"

LAB_TEST(0x00580460, 22, FUN_00580460) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00580460;
    lab::Scene sc;
    sc.global(0x006B5D98, 0xC8);
    sc.global(0x006B5E60, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return h2::impl::FUN_00580460(ecxv, nullptr); });
    }
}
