// Differential test: ZLoadGame_ctor_00406FD0 (0x00406FD0) against the original code.
#include "lab.h"
#include "../../src/game/ZLoadGame_ctor_00406FD0.cpp"

LAB_TEST(0x00406FD0, 63, ZLoadGame_ctor_00406FD0) {
    typedef void*(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00406FD0;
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
        void* m = h2::impl::ZLoadGame_ctor_00406FD0(dst, nullptr, s);
        c.eq32((uint32_t)(uintptr_t)o, (uint32_t)(uintptr_t)m, "return (this)");
        sc.compare(c, "post-state");
    }
}
