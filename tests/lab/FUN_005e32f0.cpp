// Differential test: FUN_005e32f0 (0x005E32F0): `mov eax,0x687EE0 ; ret` (ECX never read). The full EAX (the address of the global) is compared; ECX is random.
#include "lab.h"
#include "../../src/engine/FUN_005e32f0.cpp"

LAB_TEST(0x005E32F0, 6, FUN_005e32f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E32F0;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e32f0(ecxv, nullptr); });
    }
}
