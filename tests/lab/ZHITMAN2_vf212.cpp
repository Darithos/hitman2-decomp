// Differential test: ZHITMAN2_vf212 (0x00520650) against the original code.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf212.cpp"

LAB_TEST(0x00520650, 43, ZHITMAN2_vf212) {
    typedef void*(__thiscall * Fn)(void*, const void*);             // EAX = the object at +0x1252 (the `dst` block, or null)
    const Fn original = (Fn)0x00520650;
    alignas(16) uint8_t obj[0x1260], dst[0x260], src[0x10];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(dst, sizeof dst);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, src, sizeof src);
        if (c.rng.below(4) == 0) lab::put32(obj, 0x1252, 0); else lab::putp(obj, 0x1252, dst);
        const uint8_t* s = src;
        switch (c.rng.below(6)) {                                    // source overlapping the destination: the interleaved reads see earlier writes
            case 0: s = dst + 0x244; break;
            case 1: s = dst + 0x24C; break;
            case 2: s = dst + 0x250; break;
            default: break;
        }
        sc.save();
        void* const ro = lab::Orig(c, [&] { return original(obj, s); });
        sc.keepOrig();
        void* const rm = h2::impl::ZHITMAN2_vf212(obj, nullptr, s);
        c.eq32((uint32_t)(uintptr_t)ro, (uint32_t)(uintptr_t)rm, "returns the +0x1252 object");   // one shared block set: the pointers themselves are comparable
        sc.compare(c, "post-state");
    }
}
