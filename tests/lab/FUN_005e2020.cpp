// Differential test: FUN_005e2020 (0x005E2020, `lea eax,[ecx+0x24] ; ret`) against the original code: EAX = this + 0x24 in full for any ECX (boundary and random values; nothing is dereferenced).
#include "lab.h"
#include "../../src/engine/FUN_005e2020.cpp"

LAB_TEST(0x005E2020, 4, FUN_005e2020) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E2020;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t k = c.rng.below(6);
        const uint32_t v = (k == 0) ? 0u : (k == 1) ? 0xFFFFFFDCu : (k == 2) ? 0xFFFFFFFFu : (k == 3) ? 0x7FFFFFFFu : c.rng.u32();
        void* ecxv = (void*)(uintptr_t)v;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e2020(ecxv, nullptr); });
    }
}
