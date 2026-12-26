// Differential test: FUN_005ed6f0 (0x005ED6F0, `mov eax,3 ; ret`) against the original code: EAX = 3 in full, whatever ECX/EDX are (random here); nothing is written.
#include "lab.h"
#include "../../src/engine/FUN_005ed6f0.cpp"

LAB_TEST(0x005ED6F0, 6, FUN_005ed6f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ED6F0;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        void* ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return h2::impl::FUN_005ed6f0(ecxv, nullptr); });
    }
}
