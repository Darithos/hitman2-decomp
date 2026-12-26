// Differential test: ParticleSystem_ctor_004D8E40 (0x004D8E40) against the original code.
#include "lab.h"
#include "../../src/engine/ParticleSystem_ctor_004D8E40.cpp"

LAB_TEST(0x004D8E40, 11, ParticleSystem_ctor_004D8E40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D8E40;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const arg = (void*)(uintptr_t)c.rng.u32();            // popped by RET 4, never read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ParticleSystem_ctor_004D8E40(self, nullptr, arg); });
    }
}
