// Differential test: ZLoadGame_operator_assign (0x00407010) against the original code.
#include "lab.h"
#include "../../src/game/ZLoadGame_operator_assign.cpp"

LAB_TEST(0x00407010, 77, ZLoadGame_operator_assign) {
    typedef void*(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00407010;
    alignas(16) uint8_t dst[0x40], src[0x40];
    lab::Scene sc;
    sc.add(dst, sizeof dst);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, src, sizeof src);
        const void* s = c.rng.below(8) == 0 ? (const void*)dst : (const void*)src;   // sometimes a self-copy
        sc.save();
        void* o = lab::Orig(c, [&] { return original(dst, s); });
        sc.keepOrig();
        void* m = h2::impl::ZLoadGame_operator_assign(dst, nullptr, s);
        c.eq32((uint32_t)(uintptr_t)o, (uint32_t)(uintptr_t)m, "return (this)");
        sc.compare(c, "post-state");
    }
}
