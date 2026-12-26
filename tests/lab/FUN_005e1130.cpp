// Differential test: FUN_005e1130 (0x005E1130, `mov eax,0x69C6D8 ; ret`) against the original code: EAX = the address of the global 0x0069C6D8 in full, whatever ECX/EDX are (random here).
#include "lab.h"
#include "../../src/engine/FUN_005e1130.cpp"

LAB_TEST(0x005E1130, 6, FUN_005e1130) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E1130;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        void* ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e1130(ecxv, nullptr); });
    }
}
