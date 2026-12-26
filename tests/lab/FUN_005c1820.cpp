// Differential test: FUN_005c1820 (0x005C1820): EAX = v | 1 (full 32 bits compared); ECX is random (not read).
#include "lab.h"
#include "../../src/engine/FUN_005c1820.cpp"

LAB_TEST(0x005C1820, 10, FUN_005c1820) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C1820;
    lab::Scene sc;
    alignas(16) uint8_t dummy[0x10];
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t v = (i & 7) == 0 ? (i & 8 ? 0u : 1u) : c.rng.u32();
        void* ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, v); }, [&] { return h2::impl::FUN_005c1820(ecxv, nullptr, v); });
    }
}
