// Differential test: ZActor_vf364 (0x00467E70) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf364.cpp"

LAB_TEST(0x00467E70, 32, ZActor_vf364) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00467E70;
    static const uint32_t edge[] = {5, 6, 7, 4, 8, 0, 1, 0xFFFFFFFF, 0x80000005, 0xFFFFFFFA};
    for (int i = 0; i < 3000; ++i) {
        const uint32_t v = (i & 1) ? edge[c.rng.below(10)] : (uint32_t)c.rng.below(12);
        const uint32_t o = lab::Orig(c, [&] { return original(nullptr, v); });
        const uint32_t m = h2::impl::ZActor_vf364(nullptr, nullptr, v);
        c.eq32(o, m, "return");                            // the original sets all of EAX (0 or 1)
    }
}
