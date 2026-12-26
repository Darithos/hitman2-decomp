// Differential test: ZConditionList_vf164 (0x0046F140) against the original code.
#include "lab.h"
#include "../../src/engine/ZConditionList_vf164.cpp"

LAB_TEST(0x0046F140, 104, ZConditionList_vf164) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, int32_t, int32_t, const void*, int32_t, const void*);     // `this` is not used: the call needs no ECX
    const Fn original = (Fn)0x0046F140;
    alignas(16) uint8_t A[0x20], B[0x20];
    lab::Scene sc;
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        const uint32_t fmode = c.rng.below(4);
        if (fmode == 0) lab::put32(B, 0x10, lab::get32(A, 0x10));                                   // equal floats: the integer / index path
        else if (fmode == 1) { lab::putF(A, 0x10, (float)(int)c.rng.below(3)); lab::putF(B, 0x10, (float)(int)c.rng.below(3)); }
        else if (fmode == 2) { lab::put32(A, 0x10, lab::specialF32(c.rng)); lab::put32(B, 0x10, lab::specialF32(c.rng)); }
        if (c.rng.coin()) lab::put32(B, 0x4, lab::get32(A, 0x4));                                    // equal ints: the last comparison
        else { lab::put32(A, 0x4, (uint32_t)((int)c.rng.below(5) - 2)); lab::put32(B, 0x4, (uint32_t)((int)c.rng.below(5) - 2)); }
        if (c.rng.coin()) { lab::putF(A, 0x0, (float)(int)c.rng.below(3)); lab::putF(B, 0x0, (float)(int)c.rng.below(3)); }
        else if (c.rng.coin()) { lab::put32(A, 0x0, lab::specialF32(c.rng)); lab::put32(B, 0x0, lab::specialF32(c.rng)); }
        const int32_t a2 = (int32_t)c.rng.below(3), a3 = (int32_t)c.rng.below(3), a5 = (int32_t)c.rng.below(3);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(a1, a2, a3, A, a5, B); },
                  [&] { return (uint32_t)h2::impl::ZConditionList_vf164(nullptr, nullptr, a1, a2, a3, A, a5, B); }, 0xFF);
    }
}
