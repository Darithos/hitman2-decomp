// Differential test: tmat (0x005C2B80) against the original: a true register convention (ECX = destination, EDX = source, no stack argument, plain RET) that stores the transpose of a 3x3
// dword matrix; EAX = src[4]. Source and destination are separate blocks or overlap in the same arena (dst == src, partial overlaps at dword and byte granularity): the nine
// load/store pairs run in a fixed order, so the overlap result depends on it.
#include "lab.h"
#include "../../src/engine/tmat.cpp"

LAB_TEST(0x005C2B80, 53, tmat) {
    typedef uint32_t(__fastcall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C2B80;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t other[0x40];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(other, sizeof other);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, other, sizeof other);
        uint8_t* dst = arena + 0x40;
        uint8_t* src;
        switch (c.rng.below(4)) {
            case 0: src = other; break;                                            // separate blocks
            case 1: src = dst; break;                                              // in place
            case 2: src = dst + 4 * (int)c.rng.below(17) - 32; break;              // dword-aligned overlap (both directions)
            default: src = dst - 36 + (int)c.rng.below(73); break;                 // any byte overlap
        }
        if (c.rng.below(5) == 0) std::swap(dst, src);                              // destination in `other` / elsewhere
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); }, [&] { return h2::impl::tmat(dst, src); });
    }
}
