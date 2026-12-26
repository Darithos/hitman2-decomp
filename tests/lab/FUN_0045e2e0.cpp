// Differential test: FUN_0045e2e0 (0x0045E2E0) against the original code. TRUE REGISTER CONVENTION: ECX = destination pointer, EDX = first source pointer, one stack argument (second
// source pointer, RET 4). *dst = *src1 - *src2, EAX = dst. All three pointers are drawn from one small block so that dst == src1, dst == src2, src1 == src2 and all three equal happen
// (the sources are read before the store).
#include "lab.h"
#include "../../src/engine/FUN_0045e2e0.cpp"

LAB_TEST(0x0045E2E0, 15, FUN_0045e2e0) {
    typedef void*(__fastcall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x0045E2E0;
    alignas(16) uint8_t buf[0x30];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        if (i % 5 == 0) { for (int k = 0; k < 6; ++k) lab::put32(buf, 4 * k, c.rng.below(3)); }     // tiny values: zero results, equal sources
        void* const dst = buf + 4 * c.rng.below(4);
        const void* const s1 = buf + 4 * c.rng.below(4);
        const void* const s2 = buf + 4 * c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, s1, s2); }, [&] { return h2::impl::FUN_0045e2e0(dst, s1, s2); });
    }
}
