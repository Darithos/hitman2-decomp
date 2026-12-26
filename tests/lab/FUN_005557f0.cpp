// Differential test: FUN_005557f0 (0x005557F0, `mov eax,[ecx+0x28] ; inc eax ; ret`) against the original code. The field is random with boundary values (0xFFFFFFFF wraps to 0,
// 0x7FFFFFFF); EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005557f0.cpp"

LAB_TEST(0x005557F0, 5, FUN_005557f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005557F0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t edge[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFEu, 0xFFFFFFFFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 2 == 0) lab::put32(self, 0x28, edge[c.rng.below(6)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005557f0(self, nullptr); });
    }
}
