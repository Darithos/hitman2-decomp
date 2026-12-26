// Differential test: Particle_SetVel (0x004DF030) against the original code. __thiscall, one stack argument (RET 4), EAX = the dword loaded from v+8. The source is sometimes a
// separate block, sometimes a pointer INTO `self` (overlap with this+0x24..0x2C: the interleaved load / store order is observable, also for the returned dword).
#include "lab.h"
#include "../../src/engine/Particle_SetVel.cpp"

LAB_TEST(0x004DF030, 24, Particle_SetVel) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004DF030;
    alignas(16) uint8_t self[0x40], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const void* v = src;
        if (c.rng.below(3) == 0) v = self + 4 * c.rng.below(0x10 - 2);                // overlap with this+0x24..0x2C in several alignments
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::Particle_SetVel(self, nullptr, v); });
    }
}
