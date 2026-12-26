// Differential test: FUN_00413e20 (0x00413E20) against the original code. `mov eax,ecx`: EAX = this (full EAX); the receiver is never dereferenced,
// so it is driven with a real block address and with arbitrary 32-bit values.
#include "lab.h"
#include "../../src/engine/FUN_00413e20.cpp"

LAB_TEST(0x00413E20, 3, FUN_00413e20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00413E20;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* p = (i & 1) ? (void*)self : (void*)(uintptr_t)((i & 2) ? special[(i >> 2) % 5] : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_00413e20(p, nullptr); });
    }
}
