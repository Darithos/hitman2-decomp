// Differential test: FUN_005ed0d0 (0x005ED0D0) against the original code: copy `size` bytes from [this+0x230C] to `dest` with rep movsd + rep movsb; EAX = size. The source is a separate
// 0x100-byte block, the destination another one (or, a quarter of the time, a window INSIDE the source block, so the forward-copy semantics of an overlap are compared as well). Sizes
// 0..70 cover the dword count 0 and the 0..3 tail bytes, and a few larger ones. Both blocks are compared afterwards (the copy must not write outside [dest, dest+size)).
#include "lab.h"
#include "../../src/engine/FUN_005ed0d0.cpp"

LAB_TEST(0x005ED0D0, 39, FUN_005ed0d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005ED0D0;
    alignas(16) uint8_t self[0x2400];
    alignas(16) uint8_t srcb[0x120];
    alignas(16) uint8_t dstb[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(srcb, sizeof srcb);
    sc.add(dstb, sizeof dstb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, srcb, sizeof srcb);
        lab::fill(c.rng, dstb, sizeof dstb);
        lab::putp(self, 0x230C, srcb);
        uint32_t n = c.rng.below(71);
        if (c.rng.below(16) == 0) n = 0x80 + c.rng.below(0x60);
        uint8_t* dst = dstb + c.rng.below(0x20);
        if (c.rng.below(4) == 0) dst = srcb + c.rng.below(9);                // overlapping window inside the source
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst, n); }, [&] { return h2::impl::FUN_005ed0d0(self, nullptr, dst, n); });
    }
}
