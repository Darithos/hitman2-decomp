// Differential test: FUN_005f2270 (0x005F2270, `mov eax,0x69CE88 ; ret`) against the original code. __thiscall, no argument, plain RET, ECX unused; EAX = the address of a global (full EAX compared).
#include "lab.h"
#include "../../src/engine/FUN_005f2270.cpp"

LAB_TEST(0x005F2270, 6, FUN_005f2270) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F2270;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005f2270(self, nullptr); });
    }
}
