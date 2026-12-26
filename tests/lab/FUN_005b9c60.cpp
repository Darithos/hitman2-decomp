// Differential test: FUN_005b9c60 (0x005B9C60): dst[+0x11] = src[+0x11] (unaligned dword), EAX = src. ECX is random (not read). Called as a __stdcall with two stack arguments (RET 8).
// dst and src are separate blocks, the same block, or overlapping blocks (the original reads first and then writes).
#include "lab.h"
#include "../../src/engine/FUN_005b9c60.cpp"

LAB_TEST(0x005B9C60, 17, FUN_005b9c60) {
    typedef uint32_t(__stdcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B9C60;
    alignas(16) uint8_t blk[0x60];
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, other, sizeof other);
        void* dst = other;
        void* src = blk + 0x20;
        switch (c.rng.below(5)) {
            case 0: dst = blk + 0x20; break;                                  // same object
            case 1: dst = blk + 0x20 + 1 + c.rng.below(4); break;             // overlapping
            case 2: src = other; dst = blk; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); }, [&] { return h2::impl::FUN_005b9c60(nullptr, nullptr, dst, src); });
    }
}
