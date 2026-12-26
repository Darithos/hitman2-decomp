// Differential test: ZIKLNKOBJ_vf252 (0x00471FA0) against the original code.
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf252.cpp"

LAB_TEST(0x00471FA0, 59, ZIKLNKOBJ_vf252) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00471FA0;
    alignas(16) uint8_t self[0x150], a[0x50], b[0x270];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    static const uint32_t fEdge[] = {0x44FA0000, 0x44F9FFFF, 0x44FA0001, 0x7FC00000, 0x7F800000, 0xFF800000, 0, 0x80000000, 0xC4FA0000};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0x08, a);
        lab::putp(self, 0x6C, b);
        if (c.rng.below(4) == 0) lab::put32(self, 0x13B, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 0x143, 0);
        const uint32_t flags = c.rng.u32();
        lab::put32(a, 0x3C, c.rng.coin() ? (flags | 0x1000u) : (flags & ~0x1000u));
        lab::put32(b, 0x25B, c.rng.coin() ? fEdge[c.rng.below(9)] : (c.rng.below(3) == 0 ? c.rng.u32() : lab::specialF32q(c.rng)));
        lab::Both(c, sc, 0, [&] { return original(self); }, [&] { return (uint32_t)h2::impl::ZIKLNKOBJ_vf252(self, nullptr); }, 0xFF);
    }
}
