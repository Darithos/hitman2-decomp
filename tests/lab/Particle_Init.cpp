// Differential test: Particle_Init (0x004DF050, __thiscall(a, b, c), RET 12) against the original code. No call, no global. The two vectors a and b are separate blocks in most cases; in
// the other cases a / b alias a stretch of `this` (a = this+0x04/0x0C/0x10/0x18/0x1C, b = this+0x1C/0x20/0x24) so that the ORDER of the reads and writes is observable (a is read twice).
// EAX = b[2] in full.
#include "lab.h"
#include "../../src/engine/Particle_Init.cpp"

LAB_TEST(0x004DF050, 69, Particle_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, uint32_t);
    const Fn original = (Fn)0x004DF050;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t a[0x20];
    alignas(16) uint8_t b[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        const void* pa = a;
        const void* pb = b;
        switch (c.rng.below(10)) {
            case 1: pa = self + 0x0C; break;
            case 2: pa = self + 0x10; break;
            case 3: pa = self + 0x04; break;
            case 4: pa = self + 0x18; break;
            case 5: pa = self + 0x1C; break;
            case 6: pb = self + 0x1C; break;
            case 7: pb = self + 0x20; break;
            case 8: pb = self + 0x24; break;
            case 9: pa = self + 0x14; pb = self + 0x28; break;
            default: break;
        }
        const uint32_t cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pa, pb, cc); }, [&] { return h2::impl::Particle_Init(self, nullptr, pa, pb, cc); });
    }
}
