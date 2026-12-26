// Differential test: FUN_004132b0 (0x004132B0) against the original code. `lea eax,[ecx+0x12]`: pure pointer arithmetic, the receiver is never dereferenced,
// so it is driven with real block addresses and with arbitrary 32-bit values (wrap-around included).
#include "lab.h"
#include "../../src/engine/FUN_004132b0.cpp"

LAB_TEST(0x004132B0, 4, FUN_004132b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004132B0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFEDu, 0xFFFFFFEEu, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x12u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* p = (i & 1) ? (void*)self : (void*)(uintptr_t)((i & 2) ? special[(i >> 2) % 8] : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_004132b0(p, nullptr); });
    }
}
