// Differential test: FUN_005c1ed0 (0x005C1ED0, vec3 scale dst = src * s) against the original code. A true register convention: ECX = dst, EDX = src, one float on the stack (RET 4); no EAX result (void: the original
// never writes EAX). The three source floats and the scalar are driven through special patterns (zeros, +-1, denormal, huge, NaNs incl. signalling, infinities) and random bits; the stored floats are compared bitwise
// through the post-state. dst aliases src in some cases (in-place scale). Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "../../src/engine/FUN_005c1ed0.cpp"

LAB_TEST(0x005C1ED0, 31, FUN_005c1ed0) {
    typedef void(__fastcall * Fn)(void*, const void*, float);
    const Fn original = (Fn)0x005C1ED0;
    alignas(16) uint8_t dst[0x20];
    alignas(16) uint8_t src[0x20];
    lab::Scene sc;
    sc.add(dst, sizeof dst);
    sc.add(src, sizeof src);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, src, sizeof src);
        for (int k = 0; k < 3; ++k) lab::put32(src, k * 4, lab::specialF32(c.rng));
        const uint32_t sb = lab::specialF32(c.rng);
        float s;
        memcpy(&s, &sb, 4);
        void* d = dst;
        if (c.rng.below(6) == 0) d = src;
        lab::Both(c, sc, c.rng.u32(), [&] { original(d, src, s); }, [&] { h2::impl::FUN_005c1ed0(d, src, s); });
    }
}
