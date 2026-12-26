// Differential test: FUN_0059ebb0 (0x0059EBB0) against the original code. __thiscall, 1 stack argument (RET 4). [this] points at a parameter block whose dword at +0x37 is compared
// with [this+0x12]: equal (-> out = 1,1,1, EAX = out) or a difference d (shift count (d-1)&31, EAX = 1 << cl). Differences cover 1, 2, 3, 31, 32, 33, 255, 256, 257 and negatives.
#include "lab.h"
#include "../../src/engine/FUN_0059ebb0.cpp"

LAB_TEST(0x0059EBB0, 62, FUN_0059ebb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0059EBB0;
    alignas(16) uint8_t self[0x40], blk[0x60], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(out, sizeof out);
    static const uint32_t kD[] = {0u, 0u, 1u, 2u, 3u, 4u, 30u, 31u, 32u, 33u, 34u, 255u, 256u, 257u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x80000000u, 0x7FFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, blk);
        const uint32_t base = lab::get32(self, 0x12);
        const uint32_t d = c.rng.below(5) == 0 ? c.rng.u32() : kD[c.rng.below(sizeof kD / sizeof kD[0])];
        lab::put32(blk, 0x37, base + d);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_0059ebb0(self, nullptr, out); });
    }
}
