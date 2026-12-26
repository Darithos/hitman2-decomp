// Differential test: FUN_005529a0 (0x005529A0, __thiscall, RET 4) against the original code. The argument is driven over the boundary 0x4800 / 0x4801 (unsigned: also 0x80000000 and
// 0xFFFFFFFF); EAX = the argument on both paths is compared in full, and the post-state of the object (this+4).
#include "lab.h"
#include "../../src/engine/FUN_005529a0.cpp"

LAB_TEST(0x005529A0, 27, FUN_005529a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005529A0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t edge[] = {0u, 1u, 0x47FFu, 0x4800u, 0x4801u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i % 3 == 0) ? edge[c.rng.below(8)] : (i % 3 == 1 ? c.rng.below(0x5000) : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005529a0(self, nullptr, v); });
    }
}
