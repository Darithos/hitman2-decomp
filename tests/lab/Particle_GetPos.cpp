// Differential test: Particle_GetPos (0x004DF010) against the original code. __thiscall, one stack argument (RET 4), EAX = the destination pointer. The destination is sometimes a
// separate block, sometimes a pointer INTO `self` (overlapping source / destination: the original's load / store order is observable).
#include "lab.h"
#include "../../src/engine/Particle_GetPos.cpp"

LAB_TEST(0x004DF010, 24, Particle_GetPos) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004DF010;
    alignas(16) uint8_t self[0x40], dst[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        void* out = dst;
        if (c.rng.below(3) == 0) out = self + 4 * c.rng.below(0x10 - 3);             // overlap with this+0xC..0x14 in several alignments
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::Particle_GetPos(self, nullptr, out); });
    }
}
