// Differential test: FUN_00527dc0 (0x00527DC0, `__stdcall`-shaped virtual method: ECX not read, RET 0xC) against the original code. Three output blocks (12, 12 and 4+ bytes) are filled
// with random junk; the original and the reimplementation must write the same constants and return the third pointer (full EAX). The pointers are also driven aliased (a1 == a2,
// a2 == a3) to check that the order of the stores is the same. ECX / EDX are garbage on purpose (never read).
#include "lab.h"
#include "../../src/engine/FUN_00527dc0.cpp"

LAB_TEST(0x00527DC0, 61, FUN_00527dc0) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00527DC0;
    alignas(16) uint8_t b1[0x20];
    alignas(16) uint8_t b2[0x20];
    alignas(16) uint8_t b3[0x20];
    lab::Scene sc;
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    sc.add(b3, sizeof b3);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b2, sizeof b2);
        lab::fill(c.rng, b3, sizeof b3);
        void* a1 = b1;
        void* a2 = b2;
        void* a3 = b3;
        switch (c.rng.below(4)) {
            case 1: a2 = a1; break;
            case 2: a3 = a2; break;
            case 3: a3 = b1 + 4; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, a2, a3); }, [&] { return h2::impl::FUN_00527dc0(nullptr, nullptr, a1, a2, a3); });
    }
}
