// Differential test: FUN_005ee9f0 (0x005EE9F0, `eax=[esp+4] ; [ecx+0x4A04]=eax ; al=1 ; ret 4`) against the original code: full EAX = (a & 0xFFFFFF00) | 1 compared; the stored
// dword at this+0x4A04 is compared in the post-state.
#include "lab.h"
#include "../../src/engine/FUN_005ee9f0.cpp"

LAB_TEST(0x005EE9F0, 15, FUN_005ee9f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EE9F0;
    static alignas(16) uint8_t self[0x4A20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x49F0, 0x30);
        const uint32_t a = (i % 5 == 0) ? 0u : (i % 5 == 1) ? 0xFFFFFFFFu : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ee9f0(self, nullptr, a); });
    }
}
