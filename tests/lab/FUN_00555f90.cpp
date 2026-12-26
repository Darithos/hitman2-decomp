// Differential test: FUN_00555f90 (0x00555F90, `mov eax,2 ; ret`) against the original code, full EAX compared (random ECX / EDX on entry: the function reads neither).
#include "lab.h"
#include "../../src/engine/FUN_00555f90.cpp"

LAB_TEST(0x00555F90, 6, FUN_00555f90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00555F90;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00555f90(self, nullptr); });
    }
}
