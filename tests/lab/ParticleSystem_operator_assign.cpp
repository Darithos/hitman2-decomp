// Differential test: ParticleSystem_operator_assign (0x004D8E50) against the original code.
#include "lab.h"
#include "../../src/engine/ParticleSystem_operator_assign.cpp"

LAB_TEST(0x004D8E50, 5, ParticleSystem_operator_assign) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D8E50;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const arg = (void*)(uintptr_t)c.rng.u32();            // popped by RET 4, never read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ParticleSystem_operator_assign(self, nullptr, arg); });
    }
}
