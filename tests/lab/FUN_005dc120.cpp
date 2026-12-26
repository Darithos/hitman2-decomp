// Differential test: FUN_005dc120 (0x005DC120, `mov eax,ecx ; ret`) against the original code: EAX = this (all 32 bits compared; `this` is also driven with arbitrary values, nothing is dereferenced).
#include "lab.h"
#include "../../src/engine/FUN_005dc120.cpp"

LAB_TEST(0x005DC120, 3, FUN_005dc120) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DC120;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const p = (c.rng.below(2) == 0) ? (void*)self : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_005dc120(p, nullptr); });
    }
}
